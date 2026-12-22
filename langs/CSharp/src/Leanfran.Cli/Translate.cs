using System;
using System.Collections.Generic;
using System.Collections.Immutable;
using System.Globalization;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.CSharp.Syntax;
using Microsoft.CodeAnalysis.Operations;

namespace Leanfran.Cli;

/// <summary>
/// Translates the bound operations of a method to a Lean <c>do</c> block. A computation that can throw is a nested
/// action <c>(← e)</c>: Lean runs these from left to right, as C# evaluates the operands. An operation that is not
/// listed here is rejected.
/// </summary>
internal sealed class Translator(IMethodSymbol method, Func<IMethodSymbol, SyntaxNode, string> call)
{
    private const string Indent = "  ";

    /// <summary>The jumps of a loop. A loop of Lean's <c>for</c> has <c>break</c> and <c>continue</c>.</summary>
    private sealed record Loop(ILabelSymbol Exit, ILabelSymbol Continue, Func<string, string> Break, Func<string, string> Next);

    private readonly HashSet<ISymbol> assigned = new(SymbolEqualityComparer.Default);
    private readonly List<ISymbol> mutable = [];
    private readonly Stack<Loop> loops = new();
    private ILabelSymbol? switchExit;
    private Func<string, string> result = value => $"return {value}";
    private string resultType = "";
    private int names;
    private int depth;

    private static Unsupported Reject(IOperation operation, string? what = null) =>
        new(what ?? $"unsupported operation {operation.Kind}: {Shorten(operation.Syntax.ToString())}", operation.Syntax);

    private static string Shorten(string text)
    {
        text = string.Join(' ', text.Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries));
        return text.Length > 60 ? text[..60] + "..." : text;
    }

    /// <summary>The parameters and the body, for <c>def name</c>.</summary>
    internal (string Parameters, string Arguments, string Result, string Body) Translate(IMethodBodyOperation body)
    {
        SyntaxNode at = body.Syntax;
        CheckMethod(at);
        HostParameter[] parameters = [.. method.Parameters.Select(p => HostParameter.Of(p, at))];
        resultType = HostType.Of(method.ReturnType, at).Lean;
        foreach (IOperation operation in body.Descendants()) FindAssigned(operation);
        StringBuilder text = new();
        foreach (HostParameter p in parameters)
        {
            string name = Name(p.Symbol);
            bool converted = p.Lean != p.Type.Lean;
            string value = !converted ? name
                : p.Type.Kind == HostKind.Big ? $"Int.ofNat {name}"
                : $"{p.Type.Lean}.of{(p.Lean == "Nat" ? "Nat" : "Int")} {name}";
            if (p.Type.Lean.StartsWith("UInt", StringComparison.Ordinal) && p.Lean == "Int") value = $"{p.Type.Lean}.ofNat {name}.toNat";
            bool changes = assigned.Contains(p.Symbol);
            if (converted || changes) text.Append($"{Indent}let {(changes ? "mut " : "")}{name} : {p.Type.Lean} := {value}\n");
            if (changes) mutable.Add(p.Symbol);
        }
        if ((body.BlockBody ?? body.ExpressionBody) is not { } block) throw Reject(body, "the method has no body");
        Block(block.Operations, text, Indent);
        if (!Ends(block.Operations)) text.Append($"{Indent}throw CSharp.Exc.unreachable\n");
        return (string.Join(' ', parameters.Select(p => $"({Name(p.Symbol)} : {p.Lean})")),
            string.Join(' ', parameters.Select(p => Name(p.Symbol))), resultType, text.ToString());
    }

    private void CheckMethod(SyntaxNode at)
    {
        string? problem = method switch
        {
            { IsStatic: false } or { MethodKind: not MethodKind.Ordinary } => "not a static method",
            { IsGenericMethod: true } => "a generic method",
            { IsAsync: true } => "an async method",
            { IsExtern: true } => "an extern method",
            { ReturnsVoid: true } => "a method without a result",
            { ReturnsByRef: true } or { ReturnsByRefReadonly: true } => "a method with a reference as its result",
            _ => null,
        };
        for (INamedTypeSymbol? type = method.ContainingType; type is not null && problem is null; type = type.ContainingType)
            if (type.IsGenericType) problem = "a method of a generic type";
        if (method.ContainingType.StaticConstructors.Any(c => !c.IsImplicitlyDeclared)) problem ??= "a method of a type with a static constructor";
        if (method.ContainingType.TypeKind == TypeKind.Interface) problem ??= "a method of an interface";
        if (method.GetAttributes().Any(a => a.AttributeClass?.ContainingNamespace.ToDisplayString().StartsWith("System.Runtime", StringComparison.Ordinal) ?? true))
            problem ??= "a method with an attribute that can change its call";
        if (problem is not null) throw new Unsupported($"{method.Name} is {problem}", at);
    }

    private void FindAssigned(IOperation operation)
    {
        IOperation? target = operation switch
        {
            IAssignmentOperation assignment => assignment.Target,
            IIncrementOrDecrementOperation step => step.Target,
            _ => null,
        };
        if (Local(target) is { } symbol) assigned.Add(symbol);
        // A declaration without a value is assigned later.
        if (operation is IVariableDeclaratorOperation { Symbol: { } local } declarator && Initializer(declarator) is null) assigned.Add(local);
    }

    private static ISymbol? Local(IOperation? operation) => operation switch
    {
        ILocalReferenceOperation local => local.Local,
        IParameterReferenceOperation parameter => parameter.Parameter,
        _ => null,
    };

    private static IOperation? Initializer(IVariableDeclaratorOperation declarator) =>
        (declarator.Initializer ?? (declarator.Parent as IVariableDeclarationOperation)?.Initializer)?.Value;

    private static string Name(ISymbol symbol) =>
        symbol.Name.All(c => char.IsAsciiLetterOrDigit(c) || c == '_') ? "v_" + symbol.Name : $"«v_{symbol.Name}»";

    private static string LeanType(ITypeSymbol type, IOperation at) => HostType.Of(type.WithNullableAnnotation(NullableAnnotation.None), at.Syntax).Lean;

    // Statements

    private void Block(ImmutableArray<IOperation> statements, StringBuilder text, string indent)
    {
        int count = mutable.Count, start = text.Length;
        foreach (IOperation statement in statements) Statement(statement, text, indent);
        if (text.Length == start) text.Append($"{indent}pure ()\n");
        mutable.RemoveRange(count, mutable.Count - count);
    }

    private void Nested(IOperation statement, StringBuilder text, string indent) =>
        Block(statement is IBlockOperation block ? block.Operations : [statement], text, indent + Indent);

    /// <summary>Whether control never reaches the end of the translation of the statements.</summary>
    private static bool Ends(ImmutableArray<IOperation> statements) => statements.Length > 0 && Ends(statements[^1]);

    private static bool Ends(IOperation statement) => statement switch
    {
        IReturnOperation or IThrowOperation or IBranchOperation => true,
        IExpressionStatementOperation { Operation: IThrowOperation } => true,
        IBlockOperation block => Ends(block.Operations),
        IConditionalOperation { WhenFalse: { } other } conditional => Ends(conditional.WhenTrue) && Ends(other),
        _ => false,
    };

    private void Statement(IOperation statement, StringBuilder text, string indent)
    {
        RuntimeHelpers.EnsureSufficientExecutionStack();
        void Line(string line) => text.Append(indent).Append(line).Append('\n');
        switch (statement)
        {
            case IBlockOperation block:
                // C# rejects a local that hides one of an outer block, so the names stay distinct.
                Block(block.Operations, text, indent);
                break;
            case IEmptyOperation:
                break;
            case IReturnOperation { Kind: OperationKind.Return, ReturnedValue: { } value }:
                Line(result(Expression(value)));
                break;
            case IThrowOperation { Exception: { } exception }:
                CheckThrown(exception);
                Line("throw CSharp.Exc.thrown");
                break;
            case IExpressionStatementOperation expression:
                Effect(expression.Operation, Line);
                break;
            case IVariableDeclarationGroupOperation group:
                foreach (var declarator in group.Declarations.SelectMany(d => d.Declarators)) Declare(declarator, Line);
                break;
            case IConditionalOperation conditional:
                Line($"if {Expression(conditional.Condition)} then");
                Nested(conditional.WhenTrue, text, indent);
                if (conditional.WhenFalse is { } other)
                {
                    Line("else");
                    Nested(other, text, indent);
                }
                break;
            case ISwitchOperation choice:
                Switch(choice, text, indent);
                break;
            case IForEachLoopOperation each:
                ForEach(each, text, indent);
                break;
            case IWhileLoopOperation { ConditionIsUntil: false, Condition: { } condition, IgnoredCondition: null } loop:
                While(loop, condition, loop.ConditionIsTop, [], text, indent);
                break;
            case IForLoopOperation loop:
                int count = mutable.Count;
                foreach (IOperation before in loop.Before) Statement(before, text, indent);
                While(loop, loop.Condition, true, loop.AtLoopBottom, text, indent);
                mutable.RemoveRange(count, mutable.Count - count);
                break;
            case IBranchOperation branch:
                if (loops.TryPeek(out Loop? current) && SymbolEqualityComparer.Default.Equals(branch.Target, current.Exit))
                    text.Append(current.Break(indent));
                else if (current is not null && SymbolEqualityComparer.Default.Equals(branch.Target, current.Continue))
                    text.Append(current.Next(indent));
                else throw Reject(branch, "unsupported jump " + branch.Syntax);
                break;
            default:
                throw Reject(statement);
        }
    }

    private static void CheckThrown(IOperation exception)
    {
        while (exception is IConversionOperation { OperatorMethod: null } conversion) exception = conversion.Operand;
        // Every exception is an error, so only the evaluation of the arguments could matter, by not ending.
        if (exception is not IObjectCreationOperation { Initializer: null } creation
            || creation.Constructor?.ContainingNamespace.ToDisplayString().Split('.')[0] != "System"
            || creation.Arguments.Any(a => !a.Value.ConstantValue.HasValue && Local(a.Value) is null))
            throw Reject(exception, "unsupported exception " + Shorten(exception.Syntax.ToString()));
    }

    private void Declare(IVariableDeclaratorOperation declarator, Action<string> line)
    {
        ILocalSymbol local = declarator.Symbol;
        if (local.IsRef) throw Reject(declarator, "a local reference");
        if (local.IsConst) return;
        string type = LeanType(local.Type, declarator);
        bool changes = assigned.Contains(local);
        string value = Initializer(declarator) is { } initializer ? Expression(initializer) : "default";
        line($"let {(changes ? "mut " : "")}{Name(local)} : {type} := {value}");
        if (changes) mutable.Add(local);
    }

    private void Effect(IOperation operation, Action<string> line)
    {
        switch (operation)
        {
            case ISimpleAssignmentOperation { IsRef: false, Target: IDiscardOperation } discard:
                line($"let _ : {LeanType(discard.Value.Type!, discard)} := {Expression(discard.Value)}");
                break;
            case ISimpleAssignmentOperation { IsRef: false } assignment:
                line($"{Target(assignment.Target)} := {Expression(assignment.Value)}");
                break;
            case ICompoundAssignmentOperation { IsLifted: false } compound:
                line($"{Target(compound.Target)} := {Compound(compound)}");
                break;
            case IIncrementOrDecrementOperation { IsLifted: false } step:
                string target = Target(step.Target);
                HostType type = HostType.Of(step.Type!, step.Syntax);
                BinaryOperatorKind kind = step.Kind == OperationKind.Increment ? BinaryOperatorKind.Add : BinaryOperatorKind.Subtract;
                // The wider type of the addition never overflows for a small type, so its conversion back decides.
                line($"{target} := {Arithmetic(step, kind, type, step.IsChecked, target, One(type, step))}");
                break;
            case IInvocationOperation invocation:
                line($"let _ : {LeanType(invocation.Type!, invocation)} := {Expression(invocation)}");
                break;
            case IThrowOperation { Exception: { } exception }:
                CheckThrown(exception);
                line("throw CSharp.Exc.thrown");
                break;
            default:
                throw Reject(operation);
        }
    }

    private static string One(HostType type, IOperation at) => type.Kind switch
    {
        HostKind.Integer or HostKind.Big => $"(1 : {type.Lean})",
        HostKind.Float => $"(1.0 : {type.Lean})",
        _ => throw Reject(at),
    };

    private static string Target(IOperation target) => Local(target) is { } symbol ? Name(symbol) : throw Reject(target);

    private string Compound(ICompoundAssignmentOperation compound)
    {
        HostType target = HostType.Of(compound.Target.Type!, compound.Syntax);
        string left = Name(Local(compound.Target)!), right = Expression(compound.Value);
        HostType value = HostType.Of(compound.Value.Type!, compound.Syntax);
        BinaryOperatorKind kind = compound.OperatorKind;
        bool shift = kind is BinaryOperatorKind.LeftShift or BinaryOperatorKind.RightShift or BinaryOperatorKind.UnsignedRightShift;
        // The operands have one type, except those of a shift, whose left operand is promoted to int.
        HostType type = !shift ? value : target.Lean is "Int8" or "Int16" or "UInt8" or "UInt16" ? value : target;
        if (target.Lean != type.Lean)
        {
            if (target.Kind != HostKind.Integer || type.Kind != HostKind.Integer) throw Reject(compound);
            left = Convert(target, type, false, left);
        }
        string result = Operator(compound, kind, type, compound.IsChecked, compound.OperatorMethod, left, right);
        return target.Lean == type.Lean ? result : Convert(type, target, compound.IsChecked, result);
    }

    // The clauses of a section end in a jump out of the switch, and only the last statement can be one.
    private void Switch(ISwitchOperation choice, StringBuilder text, string indent)
    {
        string name = $"s_{++names}";
        string type = LeanType(choice.Value.Type!, choice);
        text.Append($"{indent}let {name} : {type} := {Expression(choice.Value)}\n");
        ISwitchCaseOperation? fallback = null;
        string at = indent;
        ILabelSymbol? outer = switchExit;
        switchExit = choice.ExitLabel;
        foreach (ISwitchCaseOperation section in choice.Cases)
        {
            if (section.Clauses.Any(c => c is IDefaultCaseClauseOperation))
            {
                if (section.Clauses.Length > 1) throw Reject(section, "a switch section with default and other labels");
                fallback = section;
                continue;
            }
            text.Append($"{at}if {string.Join(" || ", section.Clauses.Select(Clause))} then\n");
            Section(section, text, at + Indent);
            text.Append($"{at}else\n");
            at += Indent;
        }
        if (fallback is null) text.Append($"{at}pure ()\n");
        else Section(fallback, text, at);
        switchExit = outer;

        string Clause(ICaseClauseOperation clause) => clause switch
        {
            ISingleValueCaseClauseOperation { Value: { ConstantValue.HasValue: true } value } => $"({name} == {Expression(value)})",
            IPatternCaseClauseOperation { Guard: null } pattern => Pattern(pattern.Pattern, name),
            _ => throw Reject(clause),
        };
    }

    private void Section(ISwitchCaseOperation section, StringBuilder text, string indent)
    {
        var body = section.Body;
        if (body is [IBlockOperation block]) body = block.Operations;
        if (body.Length > 0 && body[^1] is IBranchOperation { BranchKind: BranchKind.Break } exit
            && SymbolEqualityComparer.Default.Equals(exit.Target, switchExit)) body = body.RemoveAt(body.Length - 1);
        Block(body, text, indent);
    }

    private void ForEach(IForEachLoopOperation each, StringBuilder text, string indent)
    {
        if (each.IsAsynchronous || each.LoopControlVariable is not IVariableDeclaratorOperation { Symbol: { } local }) throw Reject(each);
        IOperation source = each.Collection;
        while (source is IConversionOperation { OperatorMethod: null, IsImplicit: true } conversion) source = conversion.Operand;
        string items;
        ITypeSymbol item;
        if (source is IInvocationOperation { TargetMethod: { Name: "EnumerateRunes", ContainingType.SpecialType: SpecialType.System_String }, Instance: { } instance })
        {
            items = $"(CSharp.runes {Expression(instance)})";
            item = local.Type;
        }
        else
        {
            HostType type = HostType.Of(source.Type!.WithNullableAnnotation(NullableAnnotation.None), source.Syntax);
            if (type.Kind != HostKind.Sequence) throw Reject(source, "unsupported sequence " + Shorten(source.Syntax.ToString()));
            items = Expression(source);
            item = source.Type is IArrayTypeSymbol array ? array.ElementType : ((INamedTypeSymbol)source.Type).TypeArguments[0];
        }
        if (!SymbolEqualityComparer.Default.Equals(item, local.Type)) throw Reject(each, "a loop variable of another type than the items");
        text.Append($"{indent}for {Name(local)} in {items} do\n");
        loops.Push(new(each.ExitLabel, each.ContinueLabel, at => $"{at}break\n", at => $"{at}continue\n"));
        Nested(each.Body, text, indent);
        loops.Pop();
    }

    /// <summary>The state of a loop is the mutable locals that it assigns.</summary>
    private void While(ILoopOperation loop, IOperation? condition, bool top, ImmutableArray<IOperation> bottom, StringBuilder text, string indent)
    {
        HashSet<ISymbol> changed = new(SymbolEqualityComparer.Default);
        foreach (IOperation operation in loop.Descendants())
        {
            IOperation? target = operation switch
            {
                IAssignmentOperation assignment => assignment.Target,
                IIncrementOrDecrementOperation step => step.Target,
                _ => null,
            };
            if (Local(target) is { } symbol) changed.Add(symbol);
        }
        ISymbol[] state = [.. mutable.Where(changed.Contains)];
        string types = state.Length == 0 ? "Unit" : string.Join(" × ", state.Select(s => LeanType(TypeOf(s), loop)));
        string values = state.Length == 0 ? "()" : $"({string.Join(", ", state.Select(Name))})";
        string Item(string tuple, int i) => tuple + string.Concat(Enumerable.Repeat(".2", i)) + (i + 1 < state.Length ? ".1" : "");
        string name = $"l_{++names}";
        string inner = indent + Indent + Indent;

        text.Append($"{indent}match (← CSharp.loop (σ := {types}) (ρ := {resultType}) (fun {name} => do\n");
        for (int i = 0; i < state.Length; i++) text.Append($"{inner}let mut {Name(state[i])} := {Item(name, i)}\n");
        var outer = result;
        result = value => $"return .inr (.inr {value})";
        string Next(string at)
        {
            StringBuilder next = new();
            foreach (IOperation operation in bottom) Statement(operation, next, at);
            if (!top && condition is not null)
                next.Append($"{at}if {Expression(condition)} then\n{at}{Indent}return .inl {values}\n{at}else\n{at}{Indent}return .inr (.inl {values})\n");
            else next.Append($"{at}return .inl {values}\n");
            return next.ToString();
        }
        loops.Push(new(loop.ExitLabel, loop.ContinueLabel, at => $"{at}return .inr (.inl {values})\n", Next));
        bool endless = condition is null || condition.ConstantValue is { HasValue: true, Value: true };
        if (top && !endless)
            text.Append($"{inner}if !{Expression(condition!)} then\n{inner}{Indent}return .inr (.inl {values})\n");
        var body = loop.Body is IBlockOperation block ? block.Operations : [loop.Body];
        Block(body, text, inner);
        if (!Ends(body)) text.Append(Next(inner));
        loops.Pop();
        result = outer;
        text.Append($"{inner}) CSharp.fuel {values}) with\n");
        text.Append($"{indent}| .inl {(state.Length == 0 ? "_" : name)} =>\n");
        for (int i = 0; i < state.Length; i++) text.Append($"{indent}{Indent}{Name(state[i])} := {Item(name, i)}\n");
        if (state.Length == 0) text.Append($"{indent}{Indent}pure ()\n");
        text.Append($"{indent}| .inr {name} => {outer(name)}\n");
    }

    private static ITypeSymbol TypeOf(ISymbol symbol) => symbol is ILocalSymbol local ? local.Type : ((IParameterSymbol)symbol).Type;

    // Expressions

    private string Expression(IOperation operation)
    {
        RuntimeHelpers.EnsureSufficientExecutionStack();
        if (++depth > 1000) throw new Unsupported("RangeError: expression too deep", operation.Syntax);
        try
        {
            if (operation.ConstantValue is { HasValue: true, Value: var constant }) return Constant(operation, constant);
            return Value(operation);
        }
        finally { depth--; }
    }

    private static string Constant(IOperation at, object? value) => value switch
    {
        bool b => b ? "true" : "false",
        double d => $"(Float.ofBits {BitConverter.DoubleToUInt64Bits(d)})",
        float f => $"(Float32.ofBits {BitConverter.SingleToUInt32Bits(f)})",
        string s => Text(at, s),
        sbyte or short or int or long or byte or ushort or uint or ulong when at.Type is { TypeKind: not TypeKind.Enum } type =>
            string.Create(CultureInfo.InvariantCulture, $"({value} : {LeanType(type, at)})"),
        _ => throw Reject(at),
    };

    private static string Text(IOperation at, string value)
    {
        StringBuilder text = new("\"");
        for (int i = 0; i < value.Length;)
        {
            if (!Rune.TryGetRuneAt(value, i, out Rune rune)) throw Reject(at, "a string with an unpaired surrogate");
            i += rune.Utf16SequenceLength;
            if (rune.Value is '"' or '\\') text.Append('\\').Append(rune);
            else if (rune.Value < 0x80 && !Rune.IsControl(rune)) text.Append(rune);
            else if (rune.Value < 0x80) text.Append($"\\x{rune.Value:x2}");
            else if (Rune.IsLetter(rune)) text.Append(rune);
            else if (rune.Value <= 0xFFFF) text.Append($"\\u{rune.Value:x4}");
            else text.Append(rune);
        }
        return text.Append('"').ToString();
    }

    private string Value(IOperation operation)
    {
        switch (operation)
        {
            case ILocalReferenceOperation { Local: { IsRef: false } local }: return Name(local);
            case IParameterReferenceOperation parameter: return Name(parameter.Parameter);
            case IParenthesizedOperation parentheses: return Expression(parentheses.Operand);
            case IConversionOperation conversion: return Conversion(conversion);
            case IUnaryOperation { IsLifted: false } unary: return Unary(unary);
            case IBinaryOperation { IsLifted: false } binary: return Binary(binary);
            case IConditionalOperation { IsRef: false, WhenFalse: { } other } conditional:
                return $"(← if {Expression(conditional.Condition)} then {Branch(conditional.WhenTrue)} else {Branch(other)})";
            case ISwitchExpressionOperation choice: return SwitchExpression(choice);
            case IIsPatternOperation pattern when Local(pattern.Value) is { } symbol: return Pattern(pattern.Pattern, Name(symbol));
            case IInvocationOperation invocation: return Invocation(invocation);
            case IPropertyReferenceOperation property: return Property(property);
            case IArrayElementReferenceOperation { Indices: [var index] } element:
                string array = Expression(element.ArrayReference);
                return $"(← CSharp.get {array} {Index(index)})";
            case IArrayCreationOperation { Initializer: { } initializer } creation when creation.Type is IArrayTypeSymbol { IsSZArray: true }:
                return $"(#[{string.Join(", ", initializer.ElementValues.Select(Expression))}] : {LeanType(creation.Type, creation)})";
            case IDefaultValueOperation { Type: { } type }:
                HostType host = HostType.Of(type, operation.Syntax);
                if (host.Kind == HostKind.Option) return $"(none : {host.Lean})";
                if (host.Kind is HostKind.Big or HostKind.Int or HostKind.Nat) return $"(0 : {host.Lean})";
                break;
            case IObjectCreationOperation { Arguments: [{ Value: { } value }], Initializer: null } creation
                when creation.Constructor!.Parameters[0].Type.ToDisplayString() == "System.Numerics.BigInteger":
                HostType created = HostType.Of(creation.Type!, creation.Syntax);
                if (created.Kind == HostKind.Int) return Expression(value);
                if (created.Kind == HostKind.Nat) return $"(← CSharp.toNat {Expression(value)})";
                break;
        }
        throw Reject(operation);
    }

    /// <summary>Only the branch that runs can throw.</summary>
    private string Branch(IOperation operation)
    {
        while (operation is IConversionOperation { Operand: IThrowOperation thrown }) operation = thrown;
        if (operation is not IThrowOperation { Exception: { } exception }) return $"(do return {Expression(operation)})";
        CheckThrown(exception);
        return "(throw CSharp.Exc.thrown)";
    }

    private string Index(IOperation index)
    {
        string value = Expression(index);
        return HostType.Of(index.Type!, index.Syntax).Kind == HostKind.Integer ? $"(CSharp.Fixed.read {value})" : throw Reject(index);
    }

    private static (int Bits, bool Signed) Width(string lean) =>
        (int.Parse(lean.AsSpan(lean.IndexOf('t') + 1), CultureInfo.InvariantCulture), lean[0] == 'I');

    private static bool Fits(string from, string to)
    {
        var (a, signed) = Width(from);
        var (b, target) = Width(to);
        return signed == target ? a <= b : !signed && a < b;
    }

    private static string Convert(HostType from, HostType to, bool isChecked, string value) =>
        from.Lean == to.Lean ? value
        : isChecked && !Fits(from.Lean, to.Lean) ? $"(← CSharp.convertChecked (α := {from.Lean}) (β := {to.Lean}) {value})"
        : $"(CSharp.convert (α := {from.Lean}) {value} : {to.Lean})";

    private string Conversion(IConversionOperation conversion)
    {
        if (conversion.IsTryCast || conversion.Type is null || conversion.Operand.Type is null) throw Reject(conversion);
        // A collection expression and a target-typed default have no type of their own.
        HostType to = HostType.Of(conversion.Type.WithNullableAnnotation(NullableAnnotation.None), conversion.Syntax);
        HostType from = HostType.Of(conversion.Operand.Type.WithNullableAnnotation(NullableAnnotation.None), conversion.Syntax);
        string value = Expression(conversion.Operand);
        if (from.Kind == HostKind.Integer && to.Kind == HostKind.Integer && conversion.OperatorMethod is null)
            return Convert(from, to, conversion.IsChecked, value);
        if (from.Kind == to.Kind && from.Lean == to.Lean && conversion.OperatorMethod is null) return value;
        string integer = from.Kind == HostKind.Integer ? $"(CSharp.Fixed.read {value})" : from.Kind == HostKind.Nat ? $"(Int.ofNat {value})" : value;
        if (from.Kind is HostKind.Integer or HostKind.Big or HostKind.Nat or HostKind.Int)
        {
            switch (to.Kind)
            {
                case HostKind.Big or HostKind.Int: return integer;
                case HostKind.Nat:
                    return from.Kind == HostKind.Nat ? value : from.Kind == HostKind.Integer && from.Lean[0] == 'U' ? $"{value}.toNat" : $"(← CSharp.toNat {integer})";
                case HostKind.Integer: return $"(← (CSharp.checked {integer} : CSharp.M {to.Lean}))"; // BigInteger checks in any context.
                case HostKind.Float when from.Kind == HostKind.Integer: return $"({value}.to{to.Lean})";
            }
        }
        if (from.Lean == "Float32" && to.Lean == "Float") return $"({value}.toFloat)";
        if (from.Lean == "Float" && to.Lean == "Float32") return $"({value}.toFloat32)";
        throw Reject(conversion);
    }

    private string Unary(IUnaryOperation unary)
    {
        HostType type = HostType.Of(unary.Type!, unary.Syntax);
        string value = Expression(unary.Operand);
        if (unary.OperatorMethod is not null && type.Kind != HostKind.Big) throw Reject(unary);
        return (unary.OperatorKind, type.Kind) switch
        {
            (UnaryOperatorKind.Not, HostKind.Bool) => $"(!{value})",
            (UnaryOperatorKind.Plus, HostKind.Integer or HostKind.Float or HostKind.Big) => value,
            (UnaryOperatorKind.Minus, HostKind.Integer) when unary.IsChecked => $"(← CSharp.neg {value})",
            (UnaryOperatorKind.Minus, HostKind.Integer or HostKind.Float or HostKind.Big) => $"(-{value})",
            (UnaryOperatorKind.BitwiseNegation, HostKind.Integer) => $"(~~~{value})",
            _ => throw Reject(unary),
        };
    }

    private string Binary(IBinaryOperation binary)
    {
        string left = Expression(binary.LeftOperand);
        switch (binary.OperatorKind)
        {
            case BinaryOperatorKind.ConditionalAnd: return $"(← if {left} then {Branch(binary.RightOperand)} else pure false)";
            case BinaryOperatorKind.ConditionalOr: return $"(← if {left} then pure true else {Branch(binary.RightOperand)})";
        }
        string right = Expression(binary.RightOperand);
        HostType type = HostType.Of(binary.LeftOperand.Type!, binary.Syntax), other = HostType.Of(binary.RightOperand.Type!, binary.Syntax);
        bool shift = binary.OperatorKind is BinaryOperatorKind.LeftShift or BinaryOperatorKind.RightShift or BinaryOperatorKind.UnsignedRightShift;
        if (shift ? other.Lean != "Int32" : type.Lean != other.Lean) throw Reject(binary);
        return Operator(binary, binary.OperatorKind, type, binary.IsChecked, binary.OperatorMethod, left, right);
    }

    private static string Operator(IOperation at, BinaryOperatorKind kind, HostType type, bool isChecked, IMethodSymbol? method, string left, string right)
    {
        // The operators of these types compare or calculate with the numbers.
        if (method is not null && type.Kind is not (HostKind.Big or HostKind.Int or HostKind.Nat or HostKind.Rune or HostKind.String)) throw Reject(at);
        bool integer = type.Kind == HostKind.Integer, bits = type.Kind is HostKind.Integer or HostKind.Bool;
        bool ordered = type.Kind is HostKind.Integer or HostKind.Float or HostKind.Big or HostKind.Int or HostKind.Nat;
        switch (kind)
        {
            case BinaryOperatorKind.Equals when type.Kind is not (HostKind.Sequence or HostKind.Option): return $"({left} == {right})";
            case BinaryOperatorKind.NotEquals when type.Kind is not (HostKind.Sequence or HostKind.Option): return $"({left} != {right})";
            case BinaryOperatorKind.LessThan when ordered: return $"(decide ({left} < {right}))";
            case BinaryOperatorKind.LessThanOrEqual when ordered: return $"(decide ({left} ≤ {right}))";
            case BinaryOperatorKind.GreaterThan when ordered: return $"(decide ({left} > {right}))";
            case BinaryOperatorKind.GreaterThanOrEqual when ordered: return $"(decide ({left} ≥ {right}))";
            case BinaryOperatorKind.And when bits: return type.Kind == HostKind.Bool ? $"(and {left} {right})" : $"({left} &&& {right})";
            case BinaryOperatorKind.Or when bits: return type.Kind == HostKind.Bool ? $"(or {left} {right})" : $"({left} ||| {right})";
            case BinaryOperatorKind.ExclusiveOr when bits: return type.Kind == HostKind.Bool ? $"(xor {left} {right})" : $"({left} ^^^ {right})";
            case BinaryOperatorKind.LeftShift when integer: return $"(CSharp.shl {left} {right})";
            case BinaryOperatorKind.RightShift when integer: return $"(CSharp.shr {left} {right})";
            case BinaryOperatorKind.UnsignedRightShift when integer: return $"(CSharp.ushr {left} {right})";
            default: return Arithmetic(at, kind, type, isChecked, left, right);
        }
    }

    private static string Arithmetic(IOperation at, BinaryOperatorKind kind, HostType type, bool isChecked, string left, string right)
    {
        bool integer = type.Kind == HostKind.Integer, real = type.Kind is HostKind.Float or HostKind.Big;
        string? name = kind switch
        {
            BinaryOperatorKind.Add => "add",
            BinaryOperatorKind.Subtract => "sub",
            BinaryOperatorKind.Multiply => "mul",
            _ => null,
        };
        if (name is not null && (integer || real))
            return integer && isChecked ? $"(← CSharp.{name} {left} {right})"
                : $"({left} {(name == "add" ? '+' : name == "sub" ? '-' : '*')} {right})";
        if (kind == BinaryOperatorKind.Add && type.Kind == HostKind.String) return $"(← CSharp.concat {left} {right})";
        if (kind == BinaryOperatorKind.Divide)
        {
            if (integer) return $"(← CSharp.div {left} {right})";
            if (type.Kind == HostKind.Big) return $"(← CSharp.bigDiv {left} {right})";
            if (type.Kind == HostKind.Float) return $"({left} / {right})";
        }
        if (kind == BinaryOperatorKind.Remainder)
        {
            if (integer) return $"(← CSharp.rem {left} {right})";
            if (type.Kind == HostKind.Big) return $"(← CSharp.bigRem {left} {right})";
        }
        throw Reject(at);
    }

    private string SwitchExpression(ISwitchExpressionOperation choice)
    {
        if (Local(choice.Value) is not { } symbol) throw Reject(choice, "a switch expression of a value that is not a local or a parameter");
        string text = "throw CSharp.Exc.thrown";
        foreach (ISwitchExpressionArmOperation arm in choice.Arms.Reverse())
        {
            string condition = Pattern(arm.Pattern, Name(symbol));
            if (arm.Guard is { } guard) condition = $"(← if {condition} then {Branch(guard)} else pure false)";
            // The guard of a later arm runs only after the earlier patterns fail.
            text = $"(do if {condition} then {Branch(arm.Value)} else {text})";
        }
        return $"(← {text})";
    }

    /// <summary>The patterns whose test cannot throw.</summary>
    private string Pattern(IPatternOperation pattern, string value) => pattern switch
    {
        IDiscardPatternOperation => "true",
        IConstantPatternOperation { Value.ConstantValue: { HasValue: true, Value: not null } } constant
            when SymbolEqualityComparer.Default.Equals(constant.Value.Type, pattern.InputType) => $"({value} == {Expression(constant.Value)})",
        IRelationalPatternOperation { Value.ConstantValue.HasValue: true } relation
            when SymbolEqualityComparer.Default.Equals(relation.Value.Type, pattern.InputType) =>
            Operator(pattern, relation.OperatorKind, HostType.Of(relation.Value.Type!, pattern.Syntax), false, null, value, Expression(relation.Value)),
        INegatedPatternOperation negated => $"(!{Pattern(negated.Pattern, value)})",
        IBinaryPatternOperation binary =>
            $"({(binary.OperatorKind == BinaryOperatorKind.And ? "and" : "or")} {Pattern(binary.LeftPattern, value)} {Pattern(binary.RightPattern, value)})",
        _ => throw Reject(pattern),
    };

    private string Property(IPropertyReferenceOperation property)
    {
        IPropertySymbol symbol = property.Property;
        string owner = symbol.ContainingType.OriginalDefinition.ToDisplayString();
        if (property.Instance is null)
            return (owner, symbol.Name) switch
            {
                ("System.Numerics.BigInteger", "Zero") => "(0 : Int)",
                ("System.Numerics.BigInteger", "One") => "(1 : Int)",
                ("System.Numerics.BigInteger", "MinusOne") => "(-1 : Int)",
                ("Leanfran.LeanOption<T>", "None") => $"(none : {LeanType(property.Type!, property)})",
                _ => throw Reject(property),
            };
        string value = Expression(property.Instance);
        if (symbol.IsIndexer && property.Instance.Type is INamedTypeSymbol list && HostType.Of(list, property.Syntax).Kind == HostKind.Sequence)
            return $"(← CSharp.get {value} {Index(property.Arguments[0].Value)})";
        return (owner, symbol.Name) switch
        {
            ("string", "Length") => $"(CSharp.length {value})",
            ("System.Array", "Length") => $"(CSharp.count {value})",
            ("System.Text.Rune", "Value") => $"(CSharp.runeValue {value})",
            ("Leanfran.LeanOption<T>", "HasValue") => $"({value}.isSome)",
            ("Leanfran.LeanOption<T>", "Value") => $"(← CSharp.value {value})",
            (_, "Count") when owner.StartsWith("System.Collections.Generic.IReadOnlyCollection<", StringComparison.Ordinal)
                && HostType.Of(property.Instance.Type!, property.Syntax).Kind == HostKind.Sequence => $"(CSharp.count {value})",
            _ => throw Reject(property),
        };
    }

    private string Invocation(IInvocationOperation invocation)
    {
        IMethodSymbol target = invocation.TargetMethod;
        if (!target.IsStatic || invocation.IsVirtual) throw Reject(invocation, "unsupported call " + target.ToDisplayString());
        int last = -1;
        List<string> arguments = [];
        foreach (IArgumentOperation argument in invocation.Arguments)
        {
            // The values are in the order of evaluation, which named arguments change.
            if (argument.ArgumentKind == ArgumentKind.ParamArray || argument.Parameter is not { RefKind: RefKind.None } parameter || parameter.Ordinal <= last)
                throw Reject(argument, "unsupported argument " + Shorten(argument.Syntax.ToString()));
            last = parameter.Ordinal;
            arguments.Add(Expression(argument.Value));
        }
        string owner = target.ContainingType.ToDisplayString();
        if (owner == "Leanfran.LeanOption" && target.Name == "Some") return $"(some {arguments[0]})";
        if (owner == "System.Math" && target.Name is ("Min" or "Max" or "Abs") && HostType.Of(target.ReturnType, invocation.Syntax).Kind == HostKind.Integer)
            return target.Name == "Abs" ? $"(← CSharp.abs {arguments[0]})" : $"(CSharp.{target.Name.ToLowerInvariant()} {arguments[0]} {arguments[1]})";
        if (target.DeclaringSyntaxReferences.Length == 0 || owner.StartsWith("Leanfran.", StringComparison.Ordinal))
            throw Reject(invocation, "unsupported call " + target.ToDisplayString());
        return $"(← {string.Join(' ', arguments.Prepend(call(target, invocation.Syntax)))})";
    }
}
