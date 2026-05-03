#pragma once

void ini_get_directive_user_success([[maybe_unused]] char ** state);
void ini_get_directive_user_failed([[maybe_unused]] char ** state);
void ini_get_directive_history_success([[maybe_unused]] char ** state);
void ini_get_directive_history_failed([[maybe_unused]] char ** state);
void ini_get_directive_database_success([[maybe_unused]] char ** state);
void ini_get_directive_database_failed([[maybe_unused]] char ** state);
void ini_get_directive_tables_success([[maybe_unused]] char ** state);
void ini_get_directive_tables_failed([[maybe_unused]] char ** state);

void ini_set_directive_user_success([[maybe_unused]] char ** state);
void ini_set_directive_user_failed([[maybe_unused]] char ** state);
void ini_set_directive_history_success([[maybe_unused]] char ** state);
void ini_set_directive_history_failed([[maybe_unused]] char ** state);
void ini_set_directive_database_success([[maybe_unused]] char ** state);
void ini_set_directive_database_failed([[maybe_unused]] char ** state);
void ini_set_directive_tables_success([[maybe_unused]] char ** state);
void ini_set_directive_tables_failed([[maybe_unused]] char ** state);
