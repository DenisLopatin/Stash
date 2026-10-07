#pragma once

void validator_config_name_success_test(void ** state);
void validator_config_name_failed_test(void ** state);
void validator_config_history_enable_success_test(void ** state);
void validator_config_history_enable_failed_test(void ** state);
void validator_config_history_disable_success_test(void ** state);
void validator_config_history_disable_failed_test(void ** state);
void validator_config_history_limit_success_test(void ** state);
void validator_config_history_limit_failed_test(void ** state);
void validator_config_tables_limit_success_test(void ** state);
void validator_config_tables_limit_failed_test(void ** state);
void validator_config_tables_size_success_test(void ** state);
void validator_config_tables_size_failed_test(void ** state);
void validator_config_main_success_test(void ** state);
void validator_config_main_failed_test(void ** state);
void validator_config_argc_failed_test(void ** state);
void validator_config_directive_failed_test(void ** state);

void validator_create_table_success_test(void ** state);
void validator_create_table_failed_test(void ** state);
void validator_create_table_varchar_0_success_test(void ** state);
void validator_create_table_varchar_0_failed_test(void ** state);
void validator_create_table_varchar_64_success_test(void ** state);
void validator_create_table_varchar_64_failed_test(void ** state);
void validator_create_table_varchar_128_success_test(void ** state);
void validator_create_table_varchar_128_failed_test(void ** state);
void validator_create_table_varchar_256_success_test(void ** state);
void validator_create_table_varchar_256_failed_test(void ** state);

void validator_delete_table_success_test(void ** state);
void validator_delete_table_failed_test(void ** state);
void validator_delete_table_noperm_failed_test(void ** state);

void validator_drop_table_success_test(void ** state);
void validator_drop_table_failed_test(void ** state);
void validator_drop_force_table_success_test(void ** state);
void validator_drop_force_table_failed_test(void ** state);

void validator_export_json_table_success_test(void ** state);
void validator_export_json_table_failed_test(void ** state);
void validator_export_tar_table_success_test(void ** state);
void validator_export_tar_table_failed_test(void ** state);

void validator_get_success_test(void ** state);
void validator_get_failed_test(void ** state);
void validator_get_crc_failed_test(void ** state);

void validator_help_success_test(void ** state);
void validator_help_failed_test(void ** state);

void validator_info_success_test(void ** state);
void validator_info_failed_test(void ** state);
void validator_info_table_success_test(void ** state);
void validator_info_table_failed_test(void ** state);

void validator_inspire_success_test(void ** state);
void validator_inspire_failed_test(void ** state);

void validator_migrate_success_test(void ** state);
void validator_migrate_failed_test(void ** state);

void validator_open_success_test(void ** state);
void validator_open_failed_test(void ** state);

void validator_optimize_success_test(void ** state);
void validator_optimize_failed_test(void ** state);
void validator_optimize_table_success_test(void ** state);
void validator_optimize_table_failed_test(void ** state);

void validator_put_success_test(void ** state);
void validator_put_key_failed_test(void ** state);
void validator_put_value_failed_test(void ** state);

void validator_redo_success_test(void ** state);
void validator_redo_failed_test(void ** state);

void validator_undo_success_test(void ** state);
void validator_undo_failed_test(void ** state);

void validator_remove_success_test(void ** state);
void validator_remove_failed_test(void ** state);

void validator_rename_success_test(void ** state);
void validator_rename_failed_test(void ** state);

void validator_restore_success_test(void ** state);
void validator_restore_failed_test(void ** state);

void validator_search_success_test(void ** state);
void validator_search_failed_test(void ** state);

void validator_show_tables_success_test(void ** state);
void validator_show_tables_failed_test(void ** state);
void validator_show_history_success_test(void ** state);
void validator_show_history_failed_test(void ** state);
void validator_show_logs_success_test(void ** state);
void validator_show_logs_failed_test(void ** state);

void validator_use_success_test(void ** state);
void validator_use_failed_test(void ** state);

void validator_version_success_test(void ** state);
void validator_version_failed_test(void ** state);

void validator_view_current_success_test(void ** state);
void validator_view_current_failed_test(void ** state);
void validator_view_other_success_test(void ** state);
void validator_view_other_failed_test(void ** state);

