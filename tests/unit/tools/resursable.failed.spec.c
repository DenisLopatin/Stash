#include <cmocka.h>

#include "resursable.h"

void resursable_failed([[maybe_unused]] void ** state) {
  const char * const url_without_protocol = "subdomain.domain.test/path/to/folder/resource.pdf";
  const char * const url_without_top_level_domain = "https://subdomain.domain/path/to/folder/resource.pdf";
  const char * const url_with_multiple_slashes = "https://subdomain.domain.test//path//to//folder//resource.pdf";
  const char * const url_with_inverted_slashes = "https://subdomain.domain.test\\path\\to\\folder\\resource.pdf";
  const char * const url_with_several_dots = "https://subdomain..domain..test/path/to/folder/resource..pdf";

  const bool result_without_protocol = resursable(url_without_protocol);
  const bool result_without_top_level_domain = resursable(url_without_top_level_domain);
  const bool result_with_multiple_slashes = resursable(url_with_multiple_slashes);
  const bool result_with_inverted_slashes = resursable(url_with_inverted_slashes);
  const bool result_with_several_dots = resursable(url_with_several_dots);

  assert_false(result_without_protocol);
  assert_false(result_without_top_level_domain);
  assert_false(result_with_multiple_slashes);
  assert_false(result_with_inverted_slashes);
  assert_false(result_with_several_dots);
}
