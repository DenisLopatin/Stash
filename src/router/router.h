#pragma once

/**
 * Gets the name of the command entered by the user.
 *
 * @file ../../tests/unit/parser.c
 */
void (*router(int argc, const char * const argv[]))(int, const char * const *);
