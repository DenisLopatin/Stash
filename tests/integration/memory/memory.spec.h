#pragma once

void allocate_memory_success([[maybe_unused]] void ** state);
void allocate_memory_failed([[maybe_unused]] void ** state);

void distribute_memory_success([[maybe_unused]] void ** state);
void distribute_memory_failed([[maybe_unused]] void ** state);

void reallocate_memory_success([[maybe_unused]] void ** state);
void reallocate_memory_failed([[maybe_unused]] void ** state);

void repay_memory_success([[maybe_unused]] void ** state);
void repay_memory_nullptr_success([[maybe_unused]] void ** state);
void repay_memory_pointer_of_pointer_success([[maybe_unused]] void ** state);

void repayment_memory_success([[maybe_unused]] void ** state);
void repayment_nullptr_memory_success([[maybe_unused]] void ** state);
