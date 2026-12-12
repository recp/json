/*
 * Copyright (c), Recep Aslantas.
 *
 * MIT License (MIT), http://opensource.org/licenses/MIT
 * Full license can be found in the LICENSE file
 */

#include <json/call/json.h>

#include <stdio.h>
#include <string.h>

static const char document[] =
  "{\"name\":\"plain\", \"name \":\"Özet  \", \"note\":\"  \","
  "\"code\" :\"TEST\", \"empty\":\"\", \" \":\"a\\\"b \","
  "\"count\" \t:\n 23  , \"child\" :{\"id \":\" ok \"}}";

static int
check_value(const json_t *object, const char *key, const char *value) {
  json_t *item;
  size_t  size;

  item = json_get(object, key);
  size = strlen(value);

  if (item && item->type == JSON_STRING && item->value
      && (size_t)item->valsize == size && memcmp(item->value, value, size) == 0)
    return 0;

  fprintf(stderr, "incorrect JSON span for key [%s]\n", key);
  return 1;
}

static int
check_document(const json_doc_t *doc) {
  json_t *root;

  if (!doc)
    return 1;

  root = doc->root;
  return check_value(root, "name", "plain")
       + check_value(root, "name ", "Özet  ")
       + check_value(root, "note", "  ")
       + check_value(root, "code", "TEST")
       + check_value(root, "empty", "")
       + check_value(root, " ", "a\\\"b ")
       + check_value(root, "count", "23")
       + check_value(json_get(root, "child"), "id ", " ok ");
}

int
main(void) {
  char        span[sizeof(document) - 1];
  const char  scalar[] = {'"', 'x', ' ', '"'};
  json_doc_t *doc;
  int         reverse, failed = 0;

  memcpy(span, document, sizeof(span));
  for (reverse = 0; reverse < 2; reverse++) {
    doc = json_parse_len(span, sizeof(span), reverse != 0);
    failed += check_document(doc);
    if (doc)
      json_free(doc);

    doc = jsonc_parse(document, reverse != 0);
    failed += check_document(doc);
    if (doc)
      jsonc_free(doc);

    /* the closing quote can be the very last byte of a bounded span. */
    doc = json_parse_len(scalar, sizeof(scalar), reverse != 0);
    if (!doc || !doc->root || doc->root->value != scalar + 1 || doc->root->valsize != 2)
      failed++;
    if (doc)
      json_free(doc);
  }

  return failed != 0;
}
