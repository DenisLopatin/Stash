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

void validator_help_success_test(void ** state);
void validator_help_failed_test(void ** state);

void validator_info_success_test(void ** state);
void validator_info_failed_test(void ** state);
void validator_info_table_success_test(void ** state);
void validator_info_table_failed_test(void ** state);

