import Std.Data.HashSet

/-! The functions of the schema `pg_catalog` of PostgreSQL 18.7 that an expression can call. -/

namespace LeanSql

private def postgresCatalogText : String := "\
  abs acos acosd acosh any_out any_value_transfn anycompatible_out anyelement_out ascii asin asind asinh atan atan2 \
  atan2d atand atanh binary_upgrade_set_record_init_privs bit bit_length bittypmodout bool booland_statefunc booleq \
  boolge boolgt boolle boollt boolne boolor_statefunc boolout boolsend bpchar bpchar_larger bpchar_pattern_ge \
  bpchar_pattern_gt bpchar_pattern_le bpchar_pattern_lt bpchar_smaller bpcharcmp bpchareq bpcharge bpchargt \
  bpchariclike bpcharicnlike bpcharicregexeq bpcharicregexne bpcharle bpcharlike bpcharlt bpcharne bpcharnlike \
  bpcharout bpcharregexeq bpcharregexne bpcharsend bpchartypmodout btboolcmp btbpchar_pattern_cmp btfloat48cmp \
  btfloat4cmp btfloat84cmp btfloat8cmp btint24cmp btint28cmp btint2cmp btint42cmp btint48cmp btint4cmp btint82cmp \
  btint84cmp btint8cmp btrim bttext_pattern_cmp bttextcmp bytea casefold cbrt ceil ceiling char char_length \
  character_length chr clock_timestamp concat concat_ws cos cosd cosh cot cotd current_database current_query \
  current_schema current_schemas current_setting current_user database_to_xml database_to_xml_and_xmlschema \
  database_to_xmlschema datemultirange dcbrt decode degrees dexp div dlog1 dlog10 dpow dround dsqrt dtrunc erf erfc \
  exp factorial float4 float48div float48eq float48ge float48gt float48le float48lt float48mi float48mul float48ne \
  float48pl float4abs float4div float4eq float4ge float4gt float4larger float4le float4lt float4mi float4mul \
  float4ne float4out float4pl float4send float4smaller float4um float4up float8 float84div float84eq float84ge \
  float84gt float84le float84lt float84mi float84mul float84ne float84pl float8abs float8div float8eq float8ge \
  float8gt float8larger float8le float8lt float8mi float8mul float8ne float8out float8pl float8send float8smaller \
  float8um float8up floor format gamma gcd gen_random_uuid generate_series get_current_ts_config getdatabaseencoding \
  getpgusername gin_cmp_tslexeme gin_compare_jsonb gist_translate_cmptype_common has_any_column_privilege \
  has_column_privilege has_database_privilege has_foreign_data_wrapper_privilege has_function_privilege \
  has_language_privilege has_parameter_privilege has_schema_privilege has_sequence_privilege has_server_privilege \
  has_table_privilege has_tablespace_privilege has_type_privilege hash_numeric hash_numeric_extended hashbool \
  hashboolextended hashbpchar hashbpcharextended hashfloat4 hashfloat4extended hashfloat8 hashfloat8extended \
  hashint2 hashint2extended hashint4 hashint4extended hashint8 hashint8extended hashtext hashtextextended \
  icu_unicode_version in_range inet_client_addr inet_client_port inet_server_addr inet_server_port initcap int2 \
  int24div int24eq int24ge int24gt int24le int24lt int24mi int24mul int24ne int24pl int28div int28eq int28ge int28gt \
  int28le int28lt int28mi int28mul int28ne int28pl int2_sum int2abs int2and int2div int2eq int2ge int2gt int2larger \
  int2le int2lt int2mi int2mod int2mul int2ne int2not int2or int2out int2pl int2send int2shl int2shr int2smaller \
  int2um int2up int2xor int4 int42div int42eq int42ge int42gt int42le int42lt int42mi int42mul int42ne int42pl \
  int48div int48eq int48ge int48gt int48le int48lt int48mi int48mul int48ne int48pl int4_sum int4abs int4and int4div \
  int4eq int4ge int4gt int4inc int4larger int4le int4lt int4mi int4mod int4mul int4multirange int4ne int4not int4or \
  int4out int4pl int4range int4range_subdiff int4send int4shl int4shr int4smaller int4um int4up int4xor int8 \
  int82div int82eq int82ge int82gt int82le int82lt int82mi int82mul int82ne int82pl int84div int84eq int84ge int84gt \
  int84le int84lt int84mi int84mul int84ne int84pl int8_sum int8abs int8and int8dec int8dec_any int8div int8eq \
  int8ge int8gt int8inc int8inc_any int8inc_float8_float8 int8larger int8le int8lt int8mi int8mod int8mul \
  int8multirange int8ne int8not int8or int8out int8pl int8range int8range_subdiff int8send int8shl int8shr \
  int8smaller int8um int8up int8xor intervaltypmodout is_normalized json_build_array json_build_object \
  jsonb_build_array jsonb_build_object lastval lcm left length lgamma like like_escape ln lo_close lo_creat \
  lo_import lo_lseek lo_lseek64 lo_tell lo_tell64 lo_truncate lo_truncate64 log log10 loread lower lpad ltrim \
  make_date make_interval make_time make_timestamp make_timestamptz md5 min_scale mod money name normalize notlike \
  now num_nonnulls num_nulls numeric numeric_abs numeric_add numeric_cmp numeric_div numeric_div_trunc numeric_eq \
  numeric_exp numeric_ge numeric_gt numeric_inc numeric_larger numeric_le numeric_ln numeric_log numeric_lt \
  numeric_mod numeric_mul numeric_ne numeric_out numeric_power numeric_send numeric_smaller numeric_sqrt numeric_sub \
  numeric_uminus numeric_uplus numerictypmodout nummultirange numrange numrange_subdiff octet_length oid overlay \
  parse_ident pg_advisory_lock pg_advisory_lock_shared pg_advisory_unlock pg_advisory_unlock_all \
  pg_advisory_unlock_shared pg_advisory_xact_lock pg_advisory_xact_lock_shared pg_available_extension_versions \
  pg_available_extensions pg_available_wal_summaries pg_backend_pid pg_backup_start pg_backup_stop pg_blocking_pids \
  pg_cancel_backend pg_clear_attribute_stats pg_clear_relation_stats pg_client_encoding pg_collation_for \
  pg_column_compression pg_column_size pg_column_toast_chunk_id pg_conf_load_time pg_config pg_control_checkpoint \
  pg_control_init pg_control_recovery pg_control_system pg_create_restore_point pg_current_logfile \
  pg_current_snapshot pg_current_wal_flush_lsn pg_current_wal_insert_lsn pg_current_wal_lsn pg_current_xact_id \
  pg_current_xact_id_if_assigned pg_cursor pg_encoding_max_length pg_encoding_to_char pg_event_trigger_ddl_commands \
  pg_event_trigger_dropped_objects pg_event_trigger_table_rewrite_oid pg_event_trigger_table_rewrite_reason \
  pg_export_snapshot pg_get_aios pg_get_backend_memory_contexts pg_get_catalog_foreign_keys pg_get_keywords \
  pg_get_loaded_modules pg_get_replication_slots pg_get_serial_sequence pg_get_shmem_allocations \
  pg_get_shmem_allocations_numa pg_get_viewdef pg_get_wait_events pg_get_wal_replay_pause_state \
  pg_get_wal_resource_managers pg_get_wal_summarizer_state pg_hba_file_rules pg_ident_file_mappings \
  pg_input_error_info pg_input_is_valid pg_is_in_recovery pg_is_wal_replay_paused pg_jit_available \
  pg_last_committed_xact pg_last_wal_receive_lsn pg_last_wal_replay_lsn pg_last_xact_replay_timestamp \
  pg_listening_channels pg_lock_status pg_log_backend_memory_contexts pg_log_standby_snapshot \
  pg_logical_emit_message pg_ls_archive_statusdir pg_ls_dir pg_ls_logdir pg_ls_logicalmapdir pg_ls_logicalsnapdir \
  pg_ls_replslotdir pg_ls_summariesdir pg_ls_tmpdir pg_ls_waldir pg_lsn pg_my_temp_schema \
  pg_notification_queue_usage pg_notify pg_numa_available pg_postmaster_start_time pg_prepared_statement \
  pg_prepared_xact pg_promote pg_read_binary_file pg_read_file pg_reload_conf pg_replication_origin_create \
  pg_replication_origin_drop pg_replication_origin_oid pg_replication_origin_progress \
  pg_replication_origin_session_is_setup pg_replication_origin_session_progress pg_replication_origin_session_reset \
  pg_replication_origin_session_setup pg_replication_origin_xact_reset pg_restore_attribute_stats \
  pg_restore_relation_stats pg_rotate_logfile pg_safe_snapshot_blocking_pids pg_settings_get_flags \
  pg_show_all_file_settings pg_show_all_settings pg_show_replication_origin_status pg_size_bytes pg_size_pretty \
  pg_sleep pg_split_walfile_name pg_stat_clear_snapshot pg_stat_file pg_stat_force_next_flush pg_stat_get_activity \
  pg_stat_get_archiver pg_stat_get_backend_activity pg_stat_get_backend_activity_start \
  pg_stat_get_backend_client_addr pg_stat_get_backend_client_port pg_stat_get_backend_dbid pg_stat_get_backend_idset \
  pg_stat_get_backend_io pg_stat_get_backend_pid pg_stat_get_backend_start pg_stat_get_backend_subxact \
  pg_stat_get_backend_userid pg_stat_get_backend_wait_event pg_stat_get_backend_wait_event_type \
  pg_stat_get_backend_wal pg_stat_get_backend_xact_start pg_stat_get_bgwriter_buf_written_clean \
  pg_stat_get_bgwriter_maxwritten_clean pg_stat_get_bgwriter_stat_reset_time pg_stat_get_buf_alloc \
  pg_stat_get_checkpointer_buffers_written pg_stat_get_checkpointer_num_performed \
  pg_stat_get_checkpointer_num_requested pg_stat_get_checkpointer_num_timed \
  pg_stat_get_checkpointer_restartpoints_performed pg_stat_get_checkpointer_restartpoints_requested \
  pg_stat_get_checkpointer_restartpoints_timed pg_stat_get_checkpointer_slru_written \
  pg_stat_get_checkpointer_stat_reset_time pg_stat_get_checkpointer_sync_time pg_stat_get_checkpointer_write_time \
  pg_stat_get_io pg_stat_get_progress_info pg_stat_get_recovery_prefetch pg_stat_get_replication_slot \
  pg_stat_get_slru pg_stat_get_snapshot_timestamp pg_stat_get_wal pg_stat_get_wal_receiver pg_stat_get_wal_senders \
  pg_stat_reset pg_stat_reset_backend_stats pg_stat_reset_replication_slot pg_stat_reset_shared pg_stat_reset_slru \
  pg_stop_making_pinned_objects pg_switch_wal pg_sync_replication_slots pg_terminate_backend \
  pg_timezone_abbrevs_abbrevs pg_timezone_abbrevs_zone pg_timezone_names pg_trigger_depth pg_try_advisory_lock \
  pg_try_advisory_lock_shared pg_try_advisory_xact_lock pg_try_advisory_xact_lock_shared pg_typeof \
  pg_wal_replay_pause pg_wal_replay_resume phraseto_tsquery pi plainto_tsquery plpgsql_call_handler point position \
  pow power query_to_xml query_to_xml_and_xmlschema query_to_xmlschema quote_ident quote_literal quote_nullable \
  radians random random_normal regclass regexp_count regexp_instr regexp_like regexp_match regexp_matches \
  regexp_replace regexp_split_to_array regexp_split_to_table regexp_substr repeat replace reverse right round \
  row_security_active rpad rtrim scale session_user set_config setseed sign similar_escape similar_to_escape sin \
  sind sinh split_part sqrt starts_with statement_timestamp string_to_array string_to_table strpos substr substring \
  suppress_redundant_updates_trigger system_user tan tand tanh text text_ge text_gt text_larger text_le text_lt \
  text_pattern_ge text_pattern_gt text_pattern_le text_pattern_lt text_smaller textcat texteq texticlike texticnlike \
  texticregexeq texticregexne textlen textlike textne textnlike textout textregexeq textregexne textsend timeofday \
  timestamptypmodout timestamptztypmodout timetypmodout timetztypmodout to_ascii to_bin to_char to_date to_hex \
  to_json to_jsonb to_number to_oct to_regclass to_regcollation to_regnamespace to_regoper to_regoperator to_regproc \
  to_regprocedure to_regrole to_regtype to_regtypemod to_timestamp to_tsquery to_tsvector transaction_timestamp \
  translate trim_scale trunc ts_debug ts_match_tt ts_parse ts_stat ts_token_type tsmultirange tstzmultirange \
  tsvector_update_trigger tsvector_update_trigger_column txid_current txid_current_if_assigned txid_current_snapshot \
  txid_status unicode_assigned unicode_version unique_key_recheck unistr upper uuidv4 uuidv7 varbittypmodout varchar \
  varcharout varcharsend varchartypmodout version websearch_to_tsquery width_bucket xml xml_is_well_formed \
  xml_is_well_formed_content xml_is_well_formed_document xmlcomment xmltext"

/-- PostgreSQL searches `pg_catalog` first, so a call without a schema gets one of these and not a function of the user
with the same name. -/
def Ident.postgresCatalogFunctions : Std.HashSet String := .ofList (postgresCatalogText.splitOn " ")

end LeanSql
