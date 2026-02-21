#pragma once

/**
 * Gets the name of the command entered by the user.
 *
 * @file ../../tests/unit/parser.c
 */
char * parser(int argc, const char * const argv[], void * (*handler) (const char*, int));
