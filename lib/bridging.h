#pragma once

#import <assert.h>
#import <js.h>
#import <stdlib.h>

#import <Foundation/Foundation.h>

#import "registry.h"
#import "values.h"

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

  if (type == js_null) return nil;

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

static int
bare_foundation__read_nullable_string(js_env_t *env, js_value_t *value, const char *name, NSString **result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_null) {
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

  if (kind == js_null) {
    *result = nil;

    return 0;
  }

  void *object;
  err = bare_foundation_read_type(env, registry, value, name, type, &object);
  if (err < 0) return err;

  *result = (__bridge id) object;

  return 0;
}
