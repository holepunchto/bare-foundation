#pragma once

#import <assert.h>
#import <js.h>
#import <stdlib.h>

#import <Foundation/Foundation.h>

#import "registry.h"

// These throw a JavaScript error for a value of the wrong type, and return
// whether the value was read.

static bool
bare_foundation__read_number(js_env_t *env, js_value_t *value, const char *name) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_number) return true;

  err = js_throw_type_errorf(env, NULL, "Expected a number for '%s'", name);
  assert(err == 0);

  return false;
}

static bool
bare_foundation__read_bool(js_env_t *env, js_value_t *value, const char *name, bool *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type != js_boolean) {
    err = js_throw_type_errorf(env, NULL, "Expected a boolean for '%s'", name);
    assert(err == 0);

    return false;
  }

  err = js_get_value_bool(env, value, result);
  assert(err == 0);

  return true;
}

static bool
bare_foundation__read_int32(js_env_t *env, js_value_t *value, const char *name, int32_t *result) {
  if (!bare_foundation__read_number(env, value, name)) return false;

  int err = js_get_value_int32(env, value, result);
  assert(err == 0);

  return true;
}

static bool
bare_foundation__read_double(js_env_t *env, js_value_t *value, const char *name, double *result) {
  if (!bare_foundation__read_number(env, value, name)) return false;

  int err = js_get_value_double(env, value, result);
  assert(err == 0);

  return true;
}

static NSString *
bare_foundation__to_string(js_env_t *env, js_value_t *value) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_null || type == js_undefined) return nil;

  size_t len;
  err = js_get_value_string_utf8(env, value, NULL, 0, &len);
  assert(err == 0);

  len += 1 /* NULL */;

  char *data = malloc(len);

  err = js_get_value_string_utf8(env, value, (utf8_t *) data, len, &len);
  assert(err == 0);

  NSString *result = [[[NSString alloc] initWithBytes:data length:len encoding:NSUTF8StringEncoding] autorelease];

  free(data);

  return result;
}

static bool
bare_foundation__read_string(js_env_t *env, js_value_t *value, const char *name, NSString **result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type != js_string) {
    err = js_throw_type_errorf(env, NULL, "Expected a string for '%s'", name);
    assert(err == 0);

    return false;
  }

  *result = bare_foundation__to_string(env, value);

  return true;
}

static js_value_t *
bare_foundation__from_string(js_env_t *env, NSString *string) {
  int err;

  js_value_t *result;

  if (string == nil) {
    err = js_get_null(env, &result);
    assert(err == 0);
  } else {
    err = js_create_string_utf8(env, (const utf8_t *) [string UTF8String], -1, &result);
    assert(err == 0);
  }

  return result;
}

static js_value_t *
bare_foundation__from_range(js_env_t *env, NSRange range) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

#define V(name, n) \
  { \
    js_value_t *val; \
    err = js_create_int32(env, n == NSNotFound ? -1 : (int32_t) n, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, result, name, val); \
    assert(err == 0); \
  }

  V("location", range.location)
  V("length", range.length)
#undef V

  return result;
}

// The kinds of attribute value that JavaScript passes, alongside the value.
static int
bare_foundation__read_nullable_string(js_env_t *env, js_value_t *value, const char *name, NSString **result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_null || type == js_undefined) {
    *result = nil;

    return 0;
  }

  if (type != js_string) {
    err = js_throw_type_errorf(env, NULL, "Expected a string or null for '%s'", name);
    assert(err == 0);

    return -1;
  }

  size_t len;
  err = js_get_value_string_utf8(env, value, NULL, 0, &len);
  assert(err == 0);

  utf8_t *data = malloc(len + 1);

  err = js_get_value_string_utf8(env, value, data, len + 1, NULL);
  assert(err == 0);

  *result = [[[NSString alloc] initWithBytesNoCopy:data length:len encoding:NSUTF8StringEncoding freeWhenDone:YES] autorelease];

  return 0;
}

static int
bare_foundation__read_nullable_type(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *value, const char *name, Class type, id *result) {
  int err;

  js_value_type_t kind;
  err = js_typeof(env, value, &kind);
  assert(err == 0);

  if (kind == js_null || kind == js_undefined) {
    *result = nil;

    return 0;
  }

  void *object;
  err = bare_foundation_read_type(env, registry, value, name, type, &object);
  if (err < 0) return err;

  *result = (__bridge id) object;

  return 0;
}

enum {
  bare_foundation_value_value = 0,
  bare_foundation_value_object = 1,
  bare_foundation_value_url = 2,
  bare_foundation_value_array = 3,
  bare_foundation_value_dictionary = 4,
};

static bool
bare_foundation__read_dictionary(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *entries, NSDictionary<NSString *, id> **result);

// A value arrives as its kind and a payload, as `values.js` encodes it. An
// object is its tag, a URL its string, an array its encoded elements, and a
// dictionary its `[key, kind, payload]` entries. A string, number, boolean or
// `null` is its payload.
static bool
bare_foundation__read_value(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *kind, js_value_t *payload, const char *label, id *result) {
  int err;

  int32_t type;
  err = js_get_value_int32(env, kind, &type);
  assert(err == 0);

  switch (type) {
  case bare_foundation_value_object: {
    void *object;
    if (bare_foundation_read_tag(env, registry, payload, label, &object) < 0) return false;

    *result = (__bridge id) object;

    return true;
  }

  case bare_foundation_value_url: {
    NSString *string;
    if (!bare_foundation__read_string(env, payload, label, &string)) return false;

    *result = [NSURL URLWithString:string];

    return true;
  }

  case bare_foundation_value_array: {
    uint32_t len;
    err = js_get_array_length(env, payload, &len);
    assert(err == 0);

    NSMutableArray *array = [NSMutableArray arrayWithCapacity:len];

    for (uint32_t i = 0; i < len; i++) {
      js_value_t *element, *element_kind, *element_payload;
      err = js_get_element(env, payload, i, &element);
      assert(err == 0);
      err = js_get_element(env, element, 0, &element_kind);
      assert(err == 0);
      err = js_get_element(env, element, 1, &element_payload);
      assert(err == 0);

      id value;
      if (!bare_foundation__read_value(env, registry, element_kind, element_payload, label, &value)) return false;

      [array addObject:value];
    }

    *result = array;

    return true;
  }

  case bare_foundation_value_dictionary: {
    NSDictionary *dictionary;
    if (!bare_foundation__read_dictionary(env, registry, payload, &dictionary)) return false;

    *result = dictionary;

    return true;
  }
  }

  js_value_type_t t;
  err = js_typeof(env, payload, &t);
  assert(err == 0);

  if (t == js_string) {
    *result = bare_foundation__to_string(env, payload);
  } else if (t == js_number) {
    double number;
    err = js_get_value_double(env, payload, &number);
    assert(err == 0);

    *result = @(number);
  } else if (t == js_boolean) {
    bool flag;
    err = js_get_value_bool(env, payload, &flag);
    assert(err == 0);

    *result = @(flag);
  } else if (t == js_null) {
    *result = [NSNull null];
  } else {
    err = js_throw_type_errorf(env, NULL, "Expected a string, number, boolean, null, URL, array, plain object or wrapper for '%s'", label);
    assert(err == 0);

    return false;
  }

  return true;
}

static bool
bare_foundation__read_dictionary(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *entries, NSDictionary<NSString *, id> **result) {
  int err;

  uint32_t len;
  err = js_get_array_length(env, entries, &len);
  assert(err == 0);

  NSMutableDictionary<NSString *, id> *dictionary = [NSMutableDictionary dictionaryWithCapacity:len];

  for (uint32_t i = 0; i < len; i++) {
    js_value_t *entry, *key, *kind, *payload;
    err = js_get_element(env, entries, i, &entry);
    assert(err == 0);
    err = js_get_element(env, entry, 0, &key);
    assert(err == 0);
    err = js_get_element(env, entry, 1, &kind);
    assert(err == 0);
    err = js_get_element(env, entry, 2, &payload);
    assert(err == 0);

    NSString *name;
    if (!bare_foundation__read_string(env, key, "key", &name)) return false;

    id value;
    if (!bare_foundation__read_value(env, registry, kind, payload, name.UTF8String, &value)) return false;

    dictionary[name] = value;
  }

  *result = dictionary;

  return true;
}

// `nil` crosses as `null`, and anything else as dictionary entries.
static bool
bare_foundation__read_nullable_dictionary(js_env_t *env, bare_foundation_registry_t *registry, js_value_t *value, NSDictionary<NSString *, id> **result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_null) {
    *result = nil;

    return true;
  }

  return bare_foundation__read_dictionary(env, registry, value, result);
}
