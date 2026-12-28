(ns leanfran.numeric
  "Generate independent ClojureScript definitions so Closure can discard unused widths and operations.")


(defmacro fixed
  [prefix width signed?]
  (let [wide? (= width 64)
        mask (dec width)
        wrap (fn [x]
               (if wide?
                 (list (if signed? 'i64-lit 'u64-lit) x)
                 (list 'narrow width x)))
        read-arg (fn [a]
                   (cond wide? (wrap a)
                         signed? (list 'signed width a)
                         :else a))
        a (read-arg 'x)
        b (read-arg 'y)
        zero (if wide? '(js/BigInt 0) 0)
        shift (list 'bit-and mask (if wide? '(js/Number (js/BigInt.asUintN 6 y)) 'y))
        shift (if wide? (list 'js/BigInt shift) shift)
        binary {"add" (list '+ a b)
                "sub" (list '- a b)
                "mul" (list (if wide? '* 'js/Math.imul) a b)
                "div" (list 'if (list '= b zero) zero (list (if wide? '/ 'quot) a b))
                "mod" (list 'if (list '= b zero) a (list 'js* "(~{} % ~{})" a b))
                "land" (list 'bit-and a b)
                "lor" (list 'bit-or a b)
                "xor" (list 'bit-xor a b)
                "shift_left" (list 'bit-shift-left a shift)
                "shift_right" (list (if (or signed? wide?) 'bit-shift-right 'unsigned-bit-shift-right) a shift)}
        unary (merge {"neg" (wrap (list '- a))
                      "complement" (wrap (list 'bit-not a))
                      "of_nat" (wrap 'x)
                      "to_float" (list 'js/Number a)
                      "to_float32" (list 'js/Math.fround (list 'js/Number a))}
                     (if signed?
                       {"of_int" (wrap 'x)
                        "abs" (wrap (list 'if (list 'neg? a) (list '- a) a))
                        (if (= prefix "int64") "to_int_sint" "to_int") (list 'js/BigInt a)}
                       {"to_nat" (list 'js/BigInt a)})
                     (into {} (for [w [8 16 32 64 "size"]]
                                [(str "to_" (if (= "size" w)
                                              (if signed? "i" "u")
                                              (if signed? "int" "uint")) w)
                                 (if (#{64 "size"} w)
                                   (list (if signed? 'i64-lit 'u64-lit) a)
                                   (list 'narrow w a))])))
        definition (fn [op args body] (list 'defn (symbol (str "lean_" prefix "_" op)) args body))]
    (cons 'do
          (concat (for [[op form] binary] (definition op '[x y] (wrap form)))
                  (for [[op cmp] {"dec_eq" '= "dec_lt" '< "dec_le" '<=}]
                    (definition op '[x y] (list 'bool (list cmp a b))))
                  (for [[op form] unary] (definition op '[x] form))))))
