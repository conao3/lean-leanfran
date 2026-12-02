//! The models, compiled from Lean to Rust.

leanfran::lean! {
    #[lean(imports = ["Aeneas", "LeanRustGen.Model.leanfran_ops_test.Funs"])]
    pub mod models;
    r#"
    open Aeneas Aeneas.Std leanfran_ops_test.shapes

    def int_add8 (a : Std.U8) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.int.add8 a b

    def int_sub_i8 (a : Std.I8) (b : Std.I8) : Result Std.I8 := leanfran_ops_test.int.sub_i8 a b

    def int_sub_u32 (a : Std.U32) (b : Std.U32) : Result Std.U32 := leanfran_ops_test.int.sub_u32 a b

    def int_mul_i64 (a : Std.I64) (b : Std.I64) : Result Std.I64 := leanfran_ops_test.int.mul_i64 a b

    def int_mul_u128 (a : Std.U128) (b : Std.U128) : Result Std.U128 := leanfran_ops_test.int.mul_u128 a b

    def int_add_isize (a : Std.Isize) (b : Std.Isize) : Result Std.Isize := leanfran_ops_test.int.add_isize a b

    def int_div_i32 (a : Std.I32) (b : Std.I32) : Result Std.I32 := leanfran_ops_test.int.div_i32 a b

    def int_rem_i32 (a : Std.I32) (b : Std.I32) : Result Std.I32 := leanfran_ops_test.int.rem_i32 a b

    def int_rem_i8 (a : Std.I8) (b : Std.I8) : Result Std.I8 := leanfran_ops_test.int.rem_i8 a b

    def int_rem_isize (a : Std.Isize) (b : Std.Isize) : Result Std.Isize := leanfran_ops_test.int.rem_isize a b

    def int_rem_u8 (a : Std.U8) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.int.rem_u8 a b

    def int_neg_i128 (a : Std.I128) : Result Std.I128 := leanfran_ops_test.int.neg_i128 a

    def int_not_i8 (a : Std.I8) : Result Std.I8 := leanfran_ops_test.int.not_i8 a

    def int_and_i8 (a : Std.I8) (b : Std.I8) : Result Std.I8 := leanfran_ops_test.int.and_i8 a b

    def int_xor_i128 (a : Std.I128) (b : Std.I128) : Result Std.I128 := leanfran_ops_test.int.xor_i128 a b

    def int_bxor (a : Bool) (b : Bool) : Result Bool := leanfran_ops_test.int.bxor a b

    def int_shl_i8 (a : Std.I8) (b : Std.I32) : Result Std.I8 := leanfran_ops_test.int.shl_i8 a b

    def int_shr_i32 (a : Std.I32) (b : Std.U32) : Result Std.I32 := leanfran_ops_test.int.shr_i32 a b

    def int_shr_u64 (a : Std.U64) (b : Std.I8) : Result Std.U64 := leanfran_ops_test.int.shr_u64 a b

    def int_shl_u128 (a : Std.U128) (b : Std.U128) : Result Std.U128 := leanfran_ops_test.int.shl_u128 a b

    def int_shl_usize (a : Std.Usize) (b : Std.Usize) : Result Std.Usize := leanfran_ops_test.int.shl_usize a b

    def int_eq (a : Std.I32) (b : Std.I32) : Result Bool := leanfran_ops_test.int.eq a b

    def int_lt (a : Std.I8) (b : Std.I8) : Result Bool := leanfran_ops_test.int.lt a b

    def int_ge (a : Std.I128) (b : Std.I128) : Result Bool := leanfran_ops_test.int.ge a b

    def int_lt_bool (a : Bool) (b : Bool) : Result Bool := leanfran_ops_test.int.lt_bool a b

    def int_eq_unit (a : Unit) (b : Unit) : Result Bool := leanfran_ops_test.int.eq_unit a b

    def int_cast_i8_u128 (a : Std.I8) : Result Std.U128 := leanfran_ops_test.int.cast_i8_u128 a

    def int_cast_u64_i32 (a : Std.U64) : Result Std.I32 := leanfran_ops_test.int.cast_u64_i32 a

    def int_cast_u128_i16 (a : Std.U128) : Result Std.I16 := leanfran_ops_test.int.cast_u128_i16 a

    def int_cast_i32_usize (a : Std.I32) : Result Std.Usize := leanfran_ops_test.int.cast_i32_usize a

    def int_cast_bool_i32 (a : Bool) : Result Std.I32 := leanfran_ops_test.int.cast_bool_i32 a

    def int_from_i8 (a : Std.I8) : Result Std.I64 := leanfran_ops_test.int.from_i8 a

    def int_from_bool (a : Bool) : Result Std.U8 := leanfran_ops_test.int.from_bool a

    def int_try_into_u32 (a : Std.Usize) : Result Bool := leanfran_ops_test.int.try_into_u32 a

    def int_usize_max (a : Std.Usize) : Result Bool := leanfran_ops_test.int.usize_max a

    def int_isize_min (a : Std.Isize) : Result Bool := leanfran_ops_test.int.isize_min a

    def int_usize_bits (a : Std.U32) : Result Std.U32 := leanfran_ops_test.int.usize_bits a

    def num_wsub (a : Std.I8) (b : Std.I8) : Result Std.I8 := leanfran_ops_test.num.wsub a b

    def num_wmul (a : Std.I64) (b : Std.I64) : Result Std.I64 := leanfran_ops_test.num.wmul a b

    def num_wshl (a : Std.U8) (b : Std.U32) : Result Std.U8 := leanfran_ops_test.num.wshl a b

    def num_wshr (a : Std.I8) (b : Std.U32) : Result Std.I8 := leanfran_ops_test.num.wshr a b

    def num_cadd (a : Std.U8) (b : Std.U8) : Result (Option Std.U8) := leanfran_ops_test.num.cadd a b

    def num_csub (a : Std.I8) (b : Std.I8) : Result (Option Std.I8) := leanfran_ops_test.num.csub a b

    def num_cmul (a : Std.U64) (b : Std.U64) : Result (Option Std.U64) := leanfran_ops_test.num.cmul a b

    def num_cdiv (a : Std.I8) (b : Std.I8) : Result (Option Std.I8) := leanfran_ops_test.num.cdiv a b

    def num_crem (a : Std.I8) (b : Std.I8) : Result (Option Std.I8) := leanfran_ops_test.num.crem a b

    def num_sadd_i (a : Std.I8) (b : Std.I8) : Result Std.I8 := leanfran_ops_test.num.sadd_i a b

    def num_ssub (a : Std.U32) (b : Std.U32) : Result Std.U32 := leanfran_ops_test.num.ssub a b

    def num_ssub_i (a : Std.I128) (b : Std.I128) : Result Std.I128 := leanfran_ops_test.num.ssub_i a b

    def num_oadd_i (a : Std.I8) (b : Std.I8) : Result (Std.I8 × Bool) := leanfran_ops_test.num.oadd_i a b

    def num_osub (a : Std.U16) (b : Std.U16) : Result (Std.U16 × Bool) := leanfran_ops_test.num.osub a b

    def num_omul_i (a : Std.I128) (b : Std.I128) : Result (Std.I128 × Bool) := leanfran_ops_test.num.omul_i a b

    def num_odiv (a : Std.I8) (b : Std.I8) : Result (Std.I8 × Bool) := leanfran_ops_test.num.odiv a b

    def num_lz_i (a : Std.I32) : Result Std.U32 := leanfran_ops_test.num.lz_i a

    def num_lz128 (a : Std.U128) : Result Std.U32 := leanfran_ops_test.num.lz128 a

    def num_rl (a : Std.U8) (b : Std.U32) : Result Std.U8 := leanfran_ops_test.num.rl a b

    def num_rr128 (a : Std.U128) (b : Std.U32) : Result Std.U128 := leanfran_ops_test.num.rr128 a b

    def num_is_pow2 (a : Std.U8) : Result Bool := leanfran_ops_test.num.is_pow2 a

    def num_div_ceil (a : Std.U8) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.num.div_ceil a b

    def num_mult_of (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.num.mult_of a b

    def num_cast_u (a : Std.I128) : Result Std.U128 := leanfran_ops_test.num.cast_u a

    def num_to_le (a : Std.U32) : Result (Std.Array Std.U8 4#usize) := leanfran_ops_test.num.to_le a

    def num_from_be (a : (Std.Array Std.U8 4#usize)) : Result Std.U32 := leanfran_ops_test.num.from_be a

    def num_min (a : Std.I8) (b : Std.I8) : Result Std.I8 := leanfran_ops_test.num.min a b

    def num_cmax (a : Std.U8) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.num.cmax a b

    def num_clamp (a : Std.I8) (b : Std.I8) (c : Std.I8) : Result Std.I8 := leanfran_ops_test.num.clamp a b c

    def num_cmp (a : Std.I8) (b : Std.I8) : Result Std.I32 := leanfran_ops_test.num.cmp a b

    def opt_unwrap (a : (Option Std.U8)) : Result Std.U8 := leanfran_ops_test.opt.unwrap a

    def opt_unwrap_or (a : (Option Std.U8)) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.opt.unwrap_or a b

    def opt_is_some_and (a : (Option Std.U8)) (k : Std.U8) : Result Bool := leanfran_ops_test.opt.is_some_and a k

    def opt_map (a : (Option Std.U8)) (k : Std.U8) : Result (Option Std.U8) := leanfran_ops_test.opt.map a k

    def opt_ok_or (a : (Option Std.U8)) (e : Std.U16) : Result (core.result.Result Std.U8 Std.U16) := leanfran_ops_test.opt.ok_or a e

    def opt_take (a : (Option Std.U8)) : Result ((Option Std.U8) × (Option Std.U8)) := leanfran_ops_test.opt.take a

    def opt_question_r (a : (core.result.Result Std.U8 Std.U16)) (b : (core.result.Result Std.U8 Std.U16)) : Result (core.result.Result Std.U8 Std.U16) := leanfran_ops_test.opt.question_r a b

    def opt_question_conv (a : (core.result.Result Std.U8 Std.U8)) : Result (core.result.Result Std.U8 Std.U16) := leanfran_ops_test.opt.question_conv a

    def opt_r_map (a : (core.result.Result Std.U8 Std.U16)) (k : Std.U8) : Result (core.result.Result Std.U8 Std.U16) := leanfran_ops_test.opt.r_map a k

    def opt_r_map_err (a : (core.result.Result Std.U8 Std.U16)) (k : Std.U16) : Result (core.result.Result Std.U8 Std.U16) := leanfran_ops_test.opt.r_map_err a k

    def opt_bool_then (a : Bool) (k : Std.U8) : Result (Option Std.U8) := leanfran_ops_test.opt.bool_then a k

    def opt_opt_if_let_mut (a : (Option Std.U8)) : Result (Option Std.U8) := leanfran_ops_test.opt.opt_if_let_mut a

    def opt_opt_nested (a : (Option (Option Std.U8))) : Result Std.U8 := leanfran_ops_test.opt.opt_nested a

    def opt_let_else (a : (Option Std.U8)) : Result Std.U8 := leanfran_ops_test.opt.let_else a

    def seq_idx (s : (Slice Std.U8)) (i : Std.Usize) : Result Std.U8 := leanfran_ops_test.seq.idx s i

    def seq_set_arr (s : (Std.Array Std.U8 3#usize)) (i : Std.Usize) : Result (Std.Array Std.U8 3#usize) := leanfran_ops_test.seq.set_arr s i

    def seq_get (s : (Slice Std.U8)) (i : Std.Usize) : Result (Option Std.U8) := leanfran_ops_test.seq.get s i

    def seq_get_r (s : (Slice Std.U8)) (i : Std.Usize) (j : Std.Usize) : Result (Option Std.Usize) := leanfran_ops_test.seq.get_r s i j

    def seq_get_mut (s : (alloc.vec.Vec Std.U8)) (i : Std.Usize) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.get_mut s i

    def seq_get_mut_rf (s : (Std.Array Std.U8 4#usize)) (i : Std.Usize) : Result (Std.Array Std.U8 4#usize) := leanfran_ops_test.seq.get_mut_rf s i

    def seq_get_mut_rf_noop (s : (alloc.vec.Vec Std.U8)) (i : Std.Usize) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.get_mut_rf_noop s i

    def seq_get_mut_rt (s : (Std.Array Std.U8 4#usize)) (i : Std.Usize) : Result (Std.Array Std.U8 4#usize) := leanfran_ops_test.seq.get_mut_rt s i

    def seq_get_mut_r (s : (Std.Array Std.U8 4#usize)) (i : Std.Usize) (j : Std.Usize) : Result (Std.Array Std.U8 4#usize) := leanfran_ops_test.seq.get_mut_r s i j

    def seq_range (s : (Slice Std.U8)) (i : Std.Usize) (j : Std.Usize) : Result Std.Usize := leanfran_ops_test.seq.range s i j

    def seq_range_to (s : (Slice Std.U8)) (j : Std.Usize) : Result Std.Usize := leanfran_ops_test.seq.range_to s j

    def seq_range_from (s : (Slice Std.U8)) (i : Std.Usize) : Result Std.Usize := leanfran_ops_test.seq.range_from s i

    def seq_range_val (s : (Slice Std.U8)) (i : Std.Usize) (j : Std.Usize) (k : Std.Usize) : Result Std.U8 := leanfran_ops_test.seq.range_val s i j k

    def seq_range_mut (s : (alloc.vec.Vec Std.U8)) (i : Std.Usize) (j : Std.Usize) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.range_mut s i j

    def seq_range_mut_from (s : (alloc.vec.Vec Std.U8)) (i : Std.Usize) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.range_mut_from s i

    def seq_range_mut_arr (s : (Std.Array Std.U8 4#usize)) (i : Std.Usize) (j : Std.Usize) : Result (Std.Array Std.U8 4#usize) := leanfran_ops_test.seq.range_mut_arr s i j

    def seq_arr_range_from (s : (Std.Array Std.U8 4#usize)) (i : Std.Usize) : Result (Std.Array Std.U8 4#usize) := leanfran_ops_test.seq.arr_range_from s i

    def seq_split_at (s : (Slice Std.U8)) (i : Std.Usize) : Result (Std.Usize × Std.Usize) := leanfran_ops_test.seq.split_at s i

    def seq_split_at_mut (s : (alloc.vec.Vec Std.U8)) (i : Std.Usize) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.split_at_mut s i

    def seq_contains (s : (Slice Std.U8)) (x : Std.U8) : Result Bool := leanfran_ops_test.seq.contains s x

    def seq_swap (s : (alloc.vec.Vec Std.U8)) (i : Std.Usize) (j : Std.Usize) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.swap s i j

    def seq_reverse (s : (alloc.vec.Vec Std.U8)) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.reverse s

    def seq_fill (s : (alloc.vec.Vec Std.U8)) (x : Std.U8) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.fill s x

    def seq_copy (s : (Std.Array Std.U8 3#usize)) (t : (Slice Std.U8)) : Result (Std.Array Std.U8 3#usize) := leanfran_ops_test.seq.copy s t

    def seq_push (s : (alloc.vec.Vec Std.U8)) (x : Std.U8) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.push s x

    def seq_insert (s : (alloc.vec.Vec Std.U8)) (i : Std.Usize) (x : Std.U8) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.insert s i x

    def seq_resize (s : (alloc.vec.Vec Std.U8)) (i : Std.U8) (x : Std.U8) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.resize s i x

    def seq_extend (s : (alloc.vec.Vec Std.U8)) (t : (Slice Std.U8)) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.extend s t

    def seq_from_elem (x : Std.U8) (n : Std.U8) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.from_elem x n

    def seq_to_vec (s : (Slice Std.U8)) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.to_vec s

    def seq_arr_repeat (x : Std.U8) : Result (Std.Array Std.U8 4#usize) := leanfran_ops_test.seq.arr_repeat x

    def seq_arr_eq (s : (Std.Array Std.U8 3#usize)) (t : (Std.Array Std.U8 3#usize)) : Result Bool := leanfran_ops_test.seq.arr_eq s t

    def seq_sl_ne (s : (Slice Std.U8)) (t : (Slice Std.U8)) : Result Bool := leanfran_ops_test.seq.sl_ne s t

    def seq_v_eq (s : (alloc.vec.Vec Std.U8)) (t : (alloc.vec.Vec Std.U8)) : Result Bool := leanfran_ops_test.seq.v_eq s t

    def seq_v_ne (s : (alloc.vec.Vec Std.U8)) (t : (alloc.vec.Vec Std.U8)) : Result Bool := leanfran_ops_test.seq.v_ne s t

    def seq_arr_try (s : (Slice Std.U8)) : Result (Option (Std.Array Std.U8 2#usize)) := leanfran_ops_test.seq.arr_try s

    def seq_arr_try_mut (s : (alloc.vec.Vec Std.U8)) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.arr_try_mut s

    def seq_arr_from_fn (x : Std.U8) : Result (Std.Array Std.U8 3#usize) := leanfran_ops_test.seq.arr_from_fn x

    def seq_arr_as_mut2 (s : (Std.Array Std.U8 3#usize)) : Result (Std.Array Std.U8 3#usize) := leanfran_ops_test.seq.arr_as_mut2 s

    def seq_vec_from_arr (s : (Std.Array Std.U8 3#usize)) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.vec_from_arr s

    def seq_chunks_exact (s : (Slice Std.U8)) (n : Std.U8) : Result Std.U32 := leanfran_ops_test.seq.chunks_exact s n

    def seq_arr_pat (s : (Std.Array Std.U8 3#usize)) : Result Std.U8 := leanfran_ops_test.seq.arr_pat s

    def seq_arr2 (s : (Std.Array (Std.Array Std.U8 2#usize) 2#usize)) (i : Std.Usize) (j : Std.Usize) : Result (Std.Array (Std.Array Std.U8 2#usize) 2#usize) := leanfran_ops_test.seq.arr2 s i j

    def seq_zst (n : Std.U8) : Result Std.Usize := leanfran_ops_test.seq.zst n

    def seq_deref_mut (s : (alloc.vec.Vec Std.U8)) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.seq.deref_mut s

    def loops_range_i (a : Std.I8) (b : Std.I8) : Result Std.U32 := leanfran_ops_test.loops.range_i a b

    def loops_range_inc (a : Std.U8) (b : Std.U8) : Result Std.U32 := leanfran_ops_test.loops.range_inc a b

    def loops_range_inc_i (a : Std.I8) (b : Std.I8) : Result Std.U32 := leanfran_ops_test.loops.range_inc_i a b

    def loops_range_rev (a : Std.U8) (b : Std.U8) : Result Std.U32 := leanfran_ops_test.loops.range_rev a b

    def loops_range_rev_i (a : Std.I8) (b : Std.I8) : Result Std.U32 := leanfran_ops_test.loops.range_rev_i a b

    def loops_range_inc_rev (a : Std.U8) (b : Std.U8) : Result Std.U32 := leanfran_ops_test.loops.range_inc_rev a b

    def loops_range_inc_rev_i (a : Std.I8) (b : Std.I8) : Result Std.U32 := leanfran_ops_test.loops.range_inc_rev_i a b

    def loops_step_by (a : Std.U8) (b : Std.U8) (n : Std.U8) : Result Std.U32 := leanfran_ops_test.loops.step_by a b n

    def loops_step_by_inc (a : Std.U8) (b : Std.U8) (n : Std.U8) : Result Std.U32 := leanfran_ops_test.loops.step_by_inc a b n

    def loops_take (a : Std.U8) (b : Std.U8) (n : Std.U8) : Result Std.U32 := leanfran_ops_test.loops.take a b n

    def loops_enumerate (s : (Slice Std.U8)) : Result Std.U32 := leanfran_ops_test.loops.enumerate s

    def loops_zip (s : (Slice Std.U8)) (u : (Slice Std.U8)) : Result Std.U32 := leanfran_ops_test.loops.zip s u

    def loops_iter (s : (Slice Std.U8)) : Result Std.U32 := leanfran_ops_test.loops.iter s

    def loops_iter_rev (s : (Slice Std.U8)) : Result Std.U32 := leanfran_ops_test.loops.iter_rev s

    def loops_iter_mut (s : (alloc.vec.Vec Std.U8)) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.loops.iter_mut s

    def loops_into_iter (s : (alloc.vec.Vec Std.U8)) : Result Std.U32 := leanfran_ops_test.loops.into_iter s

    def loops_arr_ref (s : (Std.Array Std.U8 3#usize)) : Result Std.U32 := leanfran_ops_test.loops.arr_ref s

    def loops_take_while (s : (Slice Std.U8)) : Result Std.U32 := leanfran_ops_test.loops.take_while s

    def loops_next_back (s : (Slice Std.U8)) : Result Std.U32 := leanfran_ops_test.loops.next_back s

    def loops_range_next (a : Std.U8) (b : Std.U8) : Result ((Option Std.U8) × (Option Std.U8)) := leanfran_ops_test.loops.range_next a b

    def loops_shadow_end (a : Std.U8) : Result Std.U32 := leanfran_ops_test.loops.shadow_end a

    def loops_step_step (a : Std.U8) : Result Std.U32 := leanfran_ops_test.loops.step_step a

    def loops_step_next (a : Std.U8) (n : Std.U8) : Result ((Option Std.U8) × (Option Std.U8)) := leanfran_ops_test.loops.step_next a n

    def loops_range_isize_rev (a : Std.Isize) : Result Std.U32 := leanfran_ops_test.loops.range_isize_rev a

    def types_enum_lt (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.types.enum_lt a b

    def types_enum_max (a : Std.U8) (b : Std.U8) : Result Std.I32 := leanfran_ops_test.types.enum_max a b

    def types_enum_as (a : Std.U8) : Result Std.I32 := leanfran_ops_test.types.enum_as a

    def types_enum_g_as_u64 (a : Bool) : Result Std.U64 := leanfran_ops_test.types.enum_g_as_u64 a

    def types_enum_h_eq (a : Std.U8) (b : Std.U8) (x : Std.U8) (y : Std.U8) : Result Bool := leanfran_ops_test.types.enum_h_eq a b x y

    def types_enum_h_lt (a : Std.U8) (b : Std.U8) (x : Std.U8) (y : Std.U8) : Result Bool := leanfran_ops_test.types.enum_h_lt a b x y

    def types_struct_eq (a : Std.U8) (b : Std.I8) (c : Std.U8) (d : Std.I8) : Result Bool := leanfran_ops_test.types.struct_eq a b c d

    def types_struct_lt (a : Std.U8) (b : Std.I8) (c : Std.U8) (d : Std.I8) : Result Bool := leanfran_ops_test.types.struct_lt a b c d

    def types_struct_max (a : Std.U8) (b : Std.I8) (c : Std.U8) (d : Std.I8) : Result (Std.U8 × Std.I8) := leanfran_ops_test.types.struct_max a b c d

    def types_struct_default (a : Std.U8) : Result (Std.U8 × Std.I8) := leanfran_ops_test.types.struct_default a

    def types_struct_update (a : Std.U8) : Result (Std.U8 × Std.I8) := leanfran_ops_test.types.struct_update a

    def types_user_ne (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.types.user_ne a b

    def types_user_arr_eq (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.types.user_arr_eq a b

    def types_user_vec_eq (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.types.user_vec_eq a b

    def types_n_ne (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.types.n_ne a b

    def types_n_arr_eq (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.types.n_arr_eq a b

    def types_n_slice_ne (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.types.n_slice_ne a b

    def types_trait_d (a : Std.U8) : Result Std.U8 := leanfran_ops_test.types.trait_d a

    def types_trait_o (a : Std.U8) : Result Std.U8 := leanfran_ops_test.types.trait_o a

    def types_consts (a : Std.U8) : Result Std.U32 := leanfran_ops_test.types.consts a

    def types_statics (a : Std.Usize) : Result Std.U8 := leanfran_ops_test.types.statics a

    def types_op_index (a : Std.U8) : Result Std.U8 := leanfran_ops_test.types.op_index a

    def types_op_from (a : Std.U8) : Result Std.U8 := leanfran_ops_test.types.op_from a

    def types_box_mut (a : Std.U8) : Result Std.U8 := leanfran_ops_test.types.box_mut a

    def flow_dbg_assert (a : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.dbg_assert a

    def flow_assert_eq_ (a : Std.U8) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.assert_eq_ a b

    def flow_order_args (a : Std.U8) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.order_args a b

    def flow_order_bin (a : Std.U8) (b : Std.U8) : Result Std.U16 := leanfran_ops_test.flow.order_bin a b

    def flow_short_and (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.flow.short_and a b

    def flow_strict_and (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.flow.strict_and a b

    def flow_guards (a : Std.U8) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.guards a b

    def flow_guard_or (a : Std.U8) (k : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.guard_or a k

    def flow_ranges (a : Std.I8) : Result Std.U8 := leanfran_ops_test.flow.ranges a

    def flow_ranges128 (a : Std.I128) : Result Std.U8 := leanfran_ops_test.flow.ranges128 a

    def flow_binding (a : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.binding a

    def flow_nested (a : (Option (Std.U8 × Bool))) : Result Std.U8 := leanfran_ops_test.flow.nested a

    def flow_reborrow (a : Std.U8) (b : Std.U8) (c : Bool) : Result (Std.U8 × Std.U8) := leanfran_ops_test.flow.reborrow a b c

    def flow_two_phase (a : Std.U8) : Result (alloc.vec.Vec Std.U8) := leanfran_ops_test.flow.two_phase a

    def flow_mem_swap (a : Std.U8) (b : Std.U8) : Result (Std.U8 × Std.U8) := leanfran_ops_test.flow.mem_swap a b

    def flow_mem_replace (a : Std.U8) : Result (Std.U8 × Std.U8) := leanfran_ops_test.flow.mem_replace a

    def flow_while_ (a : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.while_ a

    def flow_while_let (a : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.while_let a

    def flow_recur (a : Std.U8) : Result Std.U32 := leanfran_ops_test.flow.recur a

    def flow_mutual (a : Std.U8) : Result Bool := leanfran_ops_test.flow.mutual a

    def flow_const_generic (a : (Std.Array Std.U8 3#usize)) : Result Std.Usize := leanfran_ops_test.flow.const_generic a

    def flow_closure (a : Std.U8) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.closure a b

    def flow_closure_move (a : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.closure_move a

    def flow_closure_direct (a : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.closure_direct a

    def flow_const_fn (a : Std.U32) : Result Std.U32 := leanfran_ops_test.flow.const_fn a

    def flow_uninit (a : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.uninit a

    def flow_ret_early (a : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.ret_early a

    def flow_int_overflow_branch (a : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.int_overflow_branch a

    def flow_unused_div (a : Std.U8) : Result Std.U8 := leanfran_ops_test.flow.unused_div a

    def flow_discard_idx (s : (Slice Std.U8)) : Result Std.U8 := leanfran_ops_test.flow.discard_idx s

    def flow_wild_ref (s : (Slice Std.U8)) : Result Std.U8 := leanfran_ops_test.flow.wild_ref s

    def flow_usize_const (a : Std.U64) : Result Bool := leanfran_ops_test.flow.usize_const a

    def user_c_arr (a : Std.U8) : Result Std.U8 := leanfran_ops_test.user.c_arr a

    def user_c_vec (a : Std.U8) : Result Std.U8 := leanfran_ops_test.user.c_vec a

    def user_k_box (a : Std.U8) : Result Std.U8 := leanfran_ops_test.user.k_box a

    def user_k_derive (a : Std.U8) : Result Std.U8 := leanfran_ops_test.user.k_derive a

    def user_m_from (a : Std.U8) : Result Std.U8 := leanfran_ops_test.user.m_from a

    def user_o_lt (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.user.o_lt a b

    def user_o_max (a : Std.U8) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.user.o_max a b

    def user_o_clamp (a : Std.U8) (b : Std.U8) (c : Std.U8) : Result Std.U8 := leanfran_ops_test.user.o_clamp a b c

    def user_o2_le (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.user.o2_le a b

    def user_w_max (a : Std.U8) (b : Std.U8) : Result Std.U8 := leanfran_ops_test.user.w_max a b

    def user_z_eq (a : Std.U8) (b : Std.U8) : Result Bool := leanfran_ops_test.user.z_eq a b

    def user_z_derive (a : Std.U8) (b : Std.U8) (c : Std.U8) : Result Bool := leanfran_ops_test.user.z_derive a b c

    def user_z_arr (a : Std.U8) (b : Std.U8) (c : Std.U8) : Result Bool := leanfran_ops_test.user.z_arr a b c

    def shapes_one (x : One) : Result (One × Std.U8) := leanfran_ops_test.shapes.one x

    def shapes_three (x : Three) : Result (Std.I32 × Three) := leanfran_ops_test.shapes.three x

    def shapes_only (x : Only) : Result (Std.U64 × Only) := leanfran_ops_test.shapes.only x

    def shapes_mixed (x : Mixed) : Result (Std.U64 × Bool × Std.I16 × Mixed) := leanfran_ops_test.shapes.mixed x

    def shapes_fields (x : Fields) : Result (Std.I64 × Fields) := leanfran_ops_test.shapes.fields x

    def shapes_nested (x : Nested) : Result (Std.U64 × Nested) := leanfran_ops_test.shapes.nested x

    def shapes_both (x : Both) : Result (Bool × Both) := leanfran_ops_test.shapes.both x

    def shapes_units (x : Units) : Result (Bool × Std.U64 × Units) := leanfran_ops_test.shapes.units x

    def shapes_pair (x : Pair Std.I8) : Result (Pair Std.I8) := leanfran_ops_test.shapes.pair x

    def names_id (x : Std.U8) : Result Std.U8 := leanfran_ops_test.names.id x

    def names_wrapped (x : Std.U8) : Result Std.U8 := leanfran_ops_test.names.wrapped x

    def names_asserted (x : Std.U8) : Result (Option Std.U8) := leanfran_ops_test.names.asserted x
    "#
}
