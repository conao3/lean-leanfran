@file:OptIn(
    org.jetbrains.kotlin.compiler.plugin.ExperimentalCompilerApi::class,
    org.jetbrains.kotlin.fir.symbols.SymbolInternals::class,
    org.jetbrains.kotlin.fir.declarations.DirectDeclarationsAccess::class,
    org.jetbrains.kotlin.fir.expressions.UnresolvedExpressionTypeAccess::class,
)

package io.github.conao3.leanfran.kotlin.extractor

import java.io.File
import java.util.IdentityHashMap
import org.jetbrains.kotlin.compiler.plugin.CompilerPluginRegistrar
import org.jetbrains.kotlin.config.CompilerConfiguration
import org.jetbrains.kotlin.diagnostics.DiagnosticReporter
import org.jetbrains.kotlin.fir.FirElement
import org.jetbrains.kotlin.fir.FirSession
import org.jetbrains.kotlin.fir.analysis.checkers.MppCheckerKind
import org.jetbrains.kotlin.fir.analysis.checkers.context.CheckerContext
import org.jetbrains.kotlin.fir.analysis.checkers.declaration.DeclarationCheckers
import org.jetbrains.kotlin.fir.analysis.checkers.declaration.FirDeclarationChecker
import org.jetbrains.kotlin.fir.analysis.extensions.FirAdditionalCheckersExtension
import org.jetbrains.kotlin.fir.declarations.FirAnonymousInitializer
import org.jetbrains.kotlin.fir.declarations.FirConstructor
import org.jetbrains.kotlin.fir.declarations.FirDeclaration
import org.jetbrains.kotlin.fir.declarations.FirFile
import org.jetbrains.kotlin.fir.declarations.FirNamedFunction
import org.jetbrains.kotlin.fir.declarations.FirProperty
import org.jetbrains.kotlin.fir.declarations.FirRegularClass
import org.jetbrains.kotlin.fir.declarations.FirTypeAlias
import org.jetbrains.kotlin.fir.expressions.FirAnnotation
import org.jetbrains.kotlin.fir.expressions.FirBlock
import org.jetbrains.kotlin.fir.expressions.FirBooleanOperatorExpression
import org.jetbrains.kotlin.fir.expressions.FirBreakExpression
import org.jetbrains.kotlin.fir.expressions.FirCheckNotNullCall
import org.jetbrains.kotlin.fir.expressions.FirCheckedSafeCallSubject
import org.jetbrains.kotlin.fir.expressions.FirComparisonExpression
import org.jetbrains.kotlin.fir.expressions.FirComponentCall
import org.jetbrains.kotlin.fir.expressions.FirContinueExpression
import org.jetbrains.kotlin.fir.expressions.FirDesugaredAssignmentValueReferenceExpression
import org.jetbrains.kotlin.fir.expressions.FirDoWhileLoop
import org.jetbrains.kotlin.fir.expressions.FirElvisExpression
import org.jetbrains.kotlin.fir.expressions.FirEqualityOperatorCall
import org.jetbrains.kotlin.fir.expressions.FirErrorExpression
import org.jetbrains.kotlin.fir.expressions.FirExpression
import org.jetbrains.kotlin.fir.expressions.FirFunctionCall
import org.jetbrains.kotlin.fir.expressions.FirIntegerLiteralOperatorCall
import org.jetbrains.kotlin.fir.expressions.FirLiteralExpression
import org.jetbrains.kotlin.fir.expressions.FirLoop
import org.jetbrains.kotlin.fir.expressions.FirLoopJump
import org.jetbrains.kotlin.fir.expressions.FirPropertyAccessExpression
import org.jetbrains.kotlin.fir.expressions.FirQualifiedAccessExpression
import org.jetbrains.kotlin.fir.expressions.FirResolvedQualifier
import org.jetbrains.kotlin.fir.expressions.FirReturnExpression
import org.jetbrains.kotlin.fir.expressions.FirSafeCallExpression
import org.jetbrains.kotlin.fir.expressions.FirSmartCastExpression
import org.jetbrains.kotlin.fir.expressions.FirStringConcatenationCall
import org.jetbrains.kotlin.fir.expressions.FirThisReceiverExpression
import org.jetbrains.kotlin.fir.expressions.FirThrowExpression
import org.jetbrains.kotlin.fir.expressions.FirVarargArgumentsExpression
import org.jetbrains.kotlin.fir.expressions.FirVariableAssignment
import org.jetbrains.kotlin.fir.expressions.FirWhenExpression
import org.jetbrains.kotlin.fir.expressions.FirWhenSubjectExpression
import org.jetbrains.kotlin.fir.expressions.FirWhileLoop
import org.jetbrains.kotlin.fir.expressions.impl.FirElseIfTrueCondition
import org.jetbrains.kotlin.fir.expressions.resolvedArgumentMapping
import org.jetbrains.kotlin.fir.extensions.FirExtensionRegistrar
import org.jetbrains.kotlin.fir.extensions.FirExtensionRegistrarAdapter
import org.jetbrains.kotlin.fir.references.FirErrorNamedReference
import org.jetbrains.kotlin.fir.references.FirReference
import org.jetbrains.kotlin.fir.references.FirResolvedNamedReference
import org.jetbrains.kotlin.fir.symbols.FirBasedSymbol
import org.jetbrains.kotlin.fir.symbols.impl.FirFunctionSymbol
import org.jetbrains.kotlin.fir.symbols.impl.FirReceiverParameterSymbol
import org.jetbrains.kotlin.fir.symbols.impl.FirRegularClassSymbol
import org.jetbrains.kotlin.fir.symbols.impl.FirVariableSymbol
import org.jetbrains.kotlin.fir.types.ConeClassLikeType
import org.jetbrains.kotlin.fir.types.ConeErrorType
import org.jetbrains.kotlin.fir.types.ConeKotlinType
import org.jetbrains.kotlin.fir.types.FirTypeRef
import org.jetbrains.kotlin.fir.types.classId
import org.jetbrains.kotlin.fir.types.coneTypeOrNull
import org.jetbrains.kotlin.fir.types.customAnnotations
import org.jetbrains.kotlin.fir.types.isMarkedNullable
import org.jetbrains.kotlin.fir.types.type
import org.jetbrains.kotlin.fir.visitors.FirVisitor

/**
 * Writes the resolved tree of each file as one line of JSON that names no class of the compiler.
 */
class Registrar : CompilerPluginRegistrar() {
    override val pluginId: String
        get() = "io.github.conao3.leanfran.kotlin.extractor"

    override val supportsK2: Boolean
        get() = true

    override fun ExtensionStorage.registerExtensions(configuration: CompilerConfiguration) {
        FirExtensionRegistrarAdapter.registerExtension(Extensions())
    }
}

class Extensions : FirExtensionRegistrar() {
    override fun ExtensionRegistrarContext.configurePlugin() {
        +::Checkers
    }
}

class Checkers(session: FirSession) : FirAdditionalCheckersExtension(session) {
    override val declarationCheckers: DeclarationCheckers =
        object : DeclarationCheckers() {
            override val fileCheckers: Set<FirDeclarationChecker<FirFile>> = setOf(FileChecker)
        }
}

object FileChecker : FirDeclarationChecker<FirFile>(MppCheckerKind.Common) {
    context(context: CheckerContext, reporter: DiagnosticReporter)
    override fun check(declaration: FirFile) {
        val out = System.getProperty("leanfran.extract.out") ?: return
        val text = Emitter(declaration).file()
        synchronized(FileChecker) { File(out).appendText(text + "\n") }
    }
}

private const val NAT = "io/github/conao3/leanfran/kotlin/Nat"

private fun quote(s: String): String = buildString {
    append('"')
    for (c in s) when {
        c == '"' || c == '\\' -> append('\\').append(c)
        c.code < 32 || c.isSurrogate() -> append("\\u%04x".format(c.code))
        else -> append(c)
    }
    append('"')
}

private fun obj(vararg fields: Pair<String, String?>): String =
    fields
        .filter { it.second != null }
        .joinToString(",", "{", "}") { quote(it.first) + ":" + it.second }

private fun arr(items: List<String>): String = items.joinToString(",", "[", "]")

private fun paired(s: String): Boolean {
    var i = 0
    while (i < s.length) {
        if (s[i].isSurrogate()) {
            if (!s[i].isHighSurrogate() || i + 1 == s.length || !s[i + 1].isLowSurrogate())
                return false
            i++
        }
        i++
    }
    return true
}

private class Emitter(private val file: FirFile) : FirVisitor<String, Unit>() {
    private val lines = file.sourceFileLinesMapping
    private val locals = IdentityHashMap<FirBasedSymbol<*>, Int>()
    private val loops = ArrayList<FirLoop>()
    private var current: FirNamedFunction? = null

    /** Zero-based lines and UTF-16 columns, as the compiler keeps them. */
    private fun at(e: FirElement): String? {
        val source = e.source ?: return null
        val start = lines?.getLineAndColumnByOffset(source.startOffset) ?: return null
        val end = lines.getLineAndColumnByOffset(source.endOffset)
        return quote("${start.first}:${start.second}-${end.first}:${end.second}")
    }

    private fun type(t: ConeKotlinType?): String =
        when (t) {
            is ConeErrorType -> obj("k" to quote("error"))
            is ConeClassLikeType ->
                obj(
                    "k" to quote("class"),
                    "id" to quote(t.lookupTag.classId.asString()),
                    "null" to t.isMarkedNullable.toString(),
                    "nat" to
                        t.customAnnotations
                            .any {
                                it.annotationTypeRef.coneTypeOrNull?.classId?.asString() == NAT
                            }
                            .toString(),
                    "args" to arr(t.typeArguments.map { type(it.type) }),
                )
            else ->
                obj(
                    "k" to quote("other"),
                    "repr" to quote(t?.let { it::class.java.simpleName } ?: "none"),
                )
        }

    private fun type(r: FirTypeRef): String = type(r.coneTypeOrNull)

    private fun local(s: FirBasedSymbol<*>): String =
        locals.getOrPut(s) { locals.size }.toString().let(::quote)

    private fun callee(ref: FirReference): String {
        if (ref is FirErrorNamedReference)
            return obj("k" to quote("error"), "name" to quote(ref.name.asString()))
        val symbol = (ref as? FirResolvedNamedReference)?.resolvedSymbol
        if (symbol is FirFunctionSymbol<*>) {
            val f = symbol.fir
            return obj(
                "k" to quote("fun"),
                "id" to quote(symbol.callableId.toString()),
                "dispatch" to f.dispatchReceiverType?.let(::type),
                "receiver" to f.receiverParameter?.typeRef?.let(::type),
                "params" to arr(f.valueParameters.map { type(it.returnTypeRef) }),
                "returns" to type(f.returnTypeRef),
                "origin" to quote(f.origin.toString()),
            )
        }
        if (symbol is FirVariableSymbol<*>) {
            if (symbol in locals) return obj("k" to quote("local"), "sym" to local(symbol))
            val p = symbol.fir as? FirProperty
            return obj(
                "k" to quote(if (p == null) "variable" else "prop"),
                "id" to quote(symbol.callableId?.toString() ?: symbol.name.asString()),
                "dispatch" to p?.dispatchReceiverType?.let(::type),
                "receiver" to p?.receiverParameter?.typeRef?.let(::type),
                "origin" to quote(symbol.fir.origin.toString()),
            )
        }
        return obj("k" to quote("unresolved"), "repr" to quote(ref::class.java.simpleName))
    }

    private fun node(kind: String, e: FirElement, vararg fields: Pair<String, String?>): String =
        obj(
            "n" to quote(kind),
            "at" to at(e),
            "t" to (e as? FirExpression)?.let { type(it.coneTypeOrNull) },
            *fields,
        )

    /** An element without a kind of its own is a rejection, never an omission. */
    private fun unsupported(e: FirElement, what: String): String =
        node("unsupported", e, "repr" to quote(what))

    private fun tree(e: FirElement): String = e.accept(this, Unit)

    /**
     * A tree of its own, so that one that is too deep to parse leaves the other functions as they
     * are.
     */
    private fun separate(e: FirElement): String =
        quote(
            try {
                tree(e)
            } catch (_: StackOverflowError) {
                unsupported(e, "expression too deep")
            }
        )

    private fun annotation(a: FirAnnotation): String =
        obj(
            "type" to type(a.annotationTypeRef),
            "args" to
                a.argumentMapping.mapping.entries.joinToString(",", "{", "}") { (name, value) ->
                    quote(name.asString()) + ":" + tree(value)
                },
        )

    fun file(): String =
        obj(
            "format" to "1",
            "path" to quote(file.sourceFile?.path ?: file.name),
            "package" to quote(file.packageDirective.packageFqName.asString()),
            "imports" to
                arr(
                    file.imports.map {
                        obj(
                            "name" to quote(it.importedFqName?.asString() ?: ""),
                            "star" to it.isAllUnder.toString(),
                            "alias" to it.aliasName?.let { a -> quote(a.asString()) },
                            "at" to at(it),
                        )
                    }
                ),
            "decls" to arr(file.declarations.map { declaration(it, null) }),
        )

    private fun declaration(d: FirDeclaration, owner: FirRegularClass?): String {
        val kind =
            when (d) {
                is FirNamedFunction -> return function(d, owner)
                is FirProperty -> return property(d)
                is FirRegularClass ->
                    return obj(
                        "n" to quote("class"),
                        "id" to quote(d.symbol.classId.asString()),
                        "kind" to quote(d.classKind.name),
                        "at" to at(d),
                        "supertypes" to arr(d.superTypeRefs.map(::type)),
                        "decls" to arr(d.declarations.map { declaration(it, d) }),
                    )
                is FirAnonymousInitializer -> "init"
                is FirConstructor -> "constructor"
                is FirTypeAlias -> "typealias"
                else -> "other"
            }
        return obj("n" to quote(kind), "at" to at(d))
    }

    private fun property(p: FirProperty): String {
        locals.clear()
        return obj(
            "n" to quote("property"),
            "id" to quote(p.symbol.callableId.toString()),
            "at" to at(p),
            "const" to p.status.isConst.toString(),
            "var" to p.isVar.toString(),
            "t" to type(p.returnTypeRef),
            "delegate" to (p.delegate != null).toString(),
            "getter" to (p.getter?.body != null).toString(),
            "init" to p.initializer?.let(::separate),
        )
    }

    private fun function(f: FirNamedFunction, owner: FirRegularClass?): String {
        locals.clear()
        loops.clear()
        current = f
        return obj(
            "n" to quote("function"),
            "id" to quote(f.symbol.callableId.toString()),
            "at" to at(f),
            "bodyAt" to f.body?.let(::at),
            "owner" to owner?.let { quote(it.symbol.classId.asString()) },
            "visibility" to quote(f.status.visibility.name),
            "receiver" to
                f.receiverParameter?.let {
                    obj("sym" to local(it.symbol), "t" to type(it.typeRef))
                },
            "params" to
                arr(
                    f.valueParameters.map {
                        obj(
                            "name" to quote(it.name.asString()),
                            "sym" to local(it.symbol),
                            "t" to type(it.returnTypeRef),
                            "default" to (it.defaultValue != null).toString(),
                            "vararg" to it.isVararg.toString(),
                        )
                    }
                ),
            "returns" to type(f.returnTypeRef),
            "suspend" to f.status.isSuspend.toString(),
            "external" to (f.status.isExternal || f.status.isExpect).toString(),
            "context" to f.contextParameters.isNotEmpty().toString(),
            "generic" to f.typeParameters.isNotEmpty().toString(),
            "annotations" to arr(f.annotations.map(::annotation)),
            "body" to f.body?.let(::separate),
        )
    }

    override fun visitElement(element: FirElement, data: Unit): String =
        unsupported(
            element,
            element::class.java.simpleName.removePrefix("Fir").removeSuffix("Impl"),
        )

    override fun visitErrorExpression(errorExpression: FirErrorExpression, data: Unit): String =
        node("error", errorExpression, "reason" to quote(errorExpression.diagnostic.reason))

    override fun visitBlock(block: FirBlock, data: Unit): String =
        node("block", block, "stmts" to arr(block.statements.map(::tree)))

    override fun visitLiteralExpression(
        literalExpression: FirLiteralExpression,
        data: Unit,
    ): String {
        val value = literalExpression.value
        if (value is String && !paired(value))
            return unsupported(literalExpression, "unpaired surrogate")
        return node(
            "literal",
            literalExpression,
            "kind" to quote(literalExpression.kind.toString()),
            "value" to quote(value.toString()),
        )
    }

    private fun access(
        e: FirQualifiedAccessExpression,
        kind: String,
        vararg fields: Pair<String, String?>,
    ): String =
        node(
            kind,
            e,
            "callee" to callee(e.calleeReference),
            "dispatch" to e.dispatchReceiver?.let(::tree),
            "extension" to e.extensionReceiver?.let(::tree),
            "context" to e.contextArguments.isNotEmpty().toString(),
            *fields,
        )

    override fun visitFunctionCall(functionCall: FirFunctionCall, data: Unit): String {
        val mapping = functionCall.resolvedArgumentMapping
        val parameters =
            ((functionCall.calleeReference as? FirResolvedNamedReference)?.resolvedSymbol
                    as? FirFunctionSymbol<*>)
                ?.fir
                ?.valueParameters
        return access(
            functionCall,
            "call",
            "args" to
                arr(
                    functionCall.argumentList.arguments.map { argument ->
                        val name = mapping?.get(argument)?.name
                        obj(
                            "param" to
                                quote(parameters?.indexOfFirst { it.name == name }.toString()),
                            "e" to tree(argument),
                        )
                    }
                ),
            "origin" to quote(functionCall.origin.name),
        )
    }

    override fun visitIntegerLiteralOperatorCall(
        integerLiteralOperatorCall: FirIntegerLiteralOperatorCall,
        data: Unit,
    ): String = visitFunctionCall(integerLiteralOperatorCall, data)

    override fun visitComponentCall(componentCall: FirComponentCall, data: Unit): String =
        visitFunctionCall(componentCall, data)

    override fun visitVarargArgumentsExpression(
        varargArgumentsExpression: FirVarargArgumentsExpression,
        data: Unit,
    ): String =
        node(
            "vararg",
            varargArgumentsExpression,
            "args" to arr(varargArgumentsExpression.arguments.map(::tree)),
        )

    override fun visitPropertyAccessExpression(
        propertyAccessExpression: FirPropertyAccessExpression,
        data: Unit,
    ): String = access(propertyAccessExpression, "get")

    override fun visitWhenSubjectExpression(
        whenSubjectExpression: FirWhenSubjectExpression,
        data: Unit,
    ): String = access(whenSubjectExpression, "get")

    override fun visitThisReceiverExpression(
        thisReceiverExpression: FirThisReceiverExpression,
        data: Unit,
    ): String =
        when (val symbol = thisReceiverExpression.calleeReference.boundSymbol) {
            is FirReceiverParameterSymbol ->
                if (symbol in locals) {
                    node(
                        "get",
                        thisReceiverExpression,
                        "callee" to obj("k" to quote("local"), "sym" to local(symbol)),
                    )
                } else unsupported(thisReceiverExpression, "this")
            is FirRegularClassSymbol ->
                node("this", thisReceiverExpression, "id" to quote(symbol.classId.asString()))
            else -> unsupported(thisReceiverExpression, "this")
        }

    override fun visitResolvedQualifier(
        resolvedQualifier: FirResolvedQualifier,
        data: Unit,
    ): String =
        node(
            "qualifier",
            resolvedQualifier,
            "id" to resolvedQualifier.accessedObjectSymbol?.let { quote(it.classId.asString()) },
        )

    override fun visitSmartCastExpression(
        smartCastExpression: FirSmartCastExpression,
        data: Unit,
    ): String =
        node(
            "smartcast",
            smartCastExpression,
            "to" to type(smartCastExpression.smartcastType),
            "stable" to smartCastExpression.isStable.toString(),
            "e" to tree(smartCastExpression.originalExpression),
        )

    override fun visitSafeCallExpression(
        safeCallExpression: FirSafeCallExpression,
        data: Unit,
    ): String =
        node(
            "safecall",
            safeCallExpression,
            "receiver" to tree(safeCallExpression.receiver),
            "subject" to local(safeCallExpression.checkedSubjectRef.value.let(::subject)),
            "selector" to tree(safeCallExpression.selector),
        )

    private val subjects = IdentityHashMap<FirCheckedSafeCallSubject, FirBasedSymbol<*>>()

    /** A symbol for the receiver of a safe call, which the compiler refers to by the expression. */
    private fun subject(e: FirCheckedSafeCallSubject): FirBasedSymbol<*> =
        subjects.getOrPut(e) { FirReceiverParameterSymbol() }

    override fun visitCheckedSafeCallSubject(
        checkedSafeCallSubject: FirCheckedSafeCallSubject,
        data: Unit,
    ): String =
        node(
            "get",
            checkedSafeCallSubject,
            "callee" to obj("k" to quote("local"), "sym" to local(subject(checkedSafeCallSubject))),
        )

    override fun visitDesugaredAssignmentValueReferenceExpression(
        desugaredAssignmentValueReferenceExpression: FirDesugaredAssignmentValueReferenceExpression,
        data: Unit,
    ): String = tree(desugaredAssignmentValueReferenceExpression.expressionRef.value)

    override fun visitElvisExpression(elvisExpression: FirElvisExpression, data: Unit): String =
        node(
            "elvis",
            elvisExpression,
            "lhs" to tree(elvisExpression.lhs),
            "rhs" to tree(elvisExpression.rhs),
        )

    override fun visitCheckNotNullCall(checkNotNullCall: FirCheckNotNullCall, data: Unit): String =
        node(
            "notnull",
            checkNotNullCall,
            "e" to tree(checkNotNullCall.argumentList.arguments.single()),
        )

    override fun visitThrowExpression(throwExpression: FirThrowExpression, data: Unit): String =
        node("throw", throwExpression, "e" to tree(throwExpression.exception))

    override fun visitWhenExpression(whenExpression: FirWhenExpression, data: Unit): String =
        node(
            "when",
            whenExpression,
            "subject" to whenExpression.subjectVariable?.let(::tree),
            "used" to whenExpression.usedAsExpression.toString(),
            "branches" to
                arr(
                    whenExpression.branches.map {
                        obj(
                            "cond" to
                                if (it.condition is FirElseIfTrueCondition)
                                    node("else", it.condition)
                                else tree(it.condition),
                            "result" to tree(it.result),
                        )
                    }
                ),
        )

    private fun loop(e: FirLoop, kind: String): String {
        loops.add(e)
        // The condition of do-while may use the variables of the body.
        val body = tree(e.block)
        val cond = tree(e.condition)
        loops.removeLast()
        return node(kind, e, "cond" to cond, "body" to body)
    }

    override fun visitWhileLoop(whileLoop: FirWhileLoop, data: Unit): String =
        loop(whileLoop, "while")

    override fun visitDoWhileLoop(doWhileLoop: FirDoWhileLoop, data: Unit): String =
        loop(doWhileLoop, "dowhile")

    /** The depth is 0 for the innermost loop. */
    private fun jump(e: FirLoopJump, kind: String): String {
        val index = loops.indexOfLast { it === e.target.labeledElement }
        if (index < 0) return unsupported(e, kind)
        return node(kind, e, "depth" to quote((loops.size - 1 - index).toString()))
    }

    override fun visitBreakExpression(breakExpression: FirBreakExpression, data: Unit): String =
        jump(breakExpression, "break")

    override fun visitContinueExpression(
        continueExpression: FirContinueExpression,
        data: Unit,
    ): String = jump(continueExpression, "continue")

    override fun visitReturnExpression(returnExpression: FirReturnExpression, data: Unit): String =
        if (returnExpression.target.labeledElement !== current)
            unsupported(returnExpression, "return")
        else node("return", returnExpression, "e" to tree(returnExpression.result))

    override fun visitProperty(property: FirProperty, data: Unit): String {
        if (!property.isLocal || property.delegate != null)
            return unsupported(property, "delegated property")
        // The initializer is outside the scope of the variable.
        val init = property.initializer?.let(::tree)
        return node(
            "let",
            property,
            "name" to quote(property.name.asString()),
            "sym" to local(property.symbol),
            "declared" to type(property.returnTypeRef),
            "init" to init,
        )
    }

    override fun visitVariableAssignment(
        variableAssignment: FirVariableAssignment,
        data: Unit,
    ): String =
        node(
            "assign",
            variableAssignment,
            "target" to tree(variableAssignment.lValue),
            "e" to tree(variableAssignment.rValue),
        )

    override fun visitEqualityOperatorCall(
        equalityOperatorCall: FirEqualityOperatorCall,
        data: Unit,
    ): String =
        node(
            "equals",
            equalityOperatorCall,
            "op" to quote(equalityOperatorCall.operation.name),
            "args" to arr(equalityOperatorCall.argumentList.arguments.map(::tree)),
        )

    override fun visitComparisonExpression(
        comparisonExpression: FirComparisonExpression,
        data: Unit,
    ): String =
        node(
            "compare",
            comparisonExpression,
            "op" to quote(comparisonExpression.operation.name),
            "call" to tree(comparisonExpression.compareToCall),
        )

    override fun visitBooleanOperatorExpression(
        booleanOperatorExpression: FirBooleanOperatorExpression,
        data: Unit,
    ): String =
        node(
            "logic",
            booleanOperatorExpression,
            "op" to quote(booleanOperatorExpression.kind.name),
            "lhs" to tree(booleanOperatorExpression.leftOperand),
            "rhs" to tree(booleanOperatorExpression.rightOperand),
        )

    override fun visitStringConcatenationCall(
        stringConcatenationCall: FirStringConcatenationCall,
        data: Unit,
    ): String =
        node(
            "concat",
            stringConcatenationCall,
            "args" to arr(stringConcatenationCall.argumentList.arguments.map(::tree)),
        )
}
