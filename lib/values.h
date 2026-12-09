#pragma once

#import <assert.h>
#import <js.h>
#import <string.h>

#import <CoreGraphics/CoreGraphics.h>
#import <Foundation/Foundation.h>

#import "registry.h"

static js_value_t *
bare_foundation__from_dictionary(js_env_t *env, bare_foundation_registry_t *registry, NSDictionary *dictionary, js_value_t *wrap);

static js_value_t *
bare_foundation__from_numbers(js_env_t *env, const char *names[], const double values[], size_t len) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  for (size_t i = 0; i < len; i++) {
    js_value_t *value;
    err = js_create_double(env, values[i], &value);
    assert(err == 0);

    err = js_set_named_property(env, result, names[i], value);
    assert(err == 0);
  }

  return result;
}

// A Foundation value as a JavaScript value. An object that has none is passed
// to `wrap` as a tag, which returns its wrapper.
static js_value_t *
bare_foundation__from_value(js_env_t *env, bare_foundation_registry_t *registry, id value, js_value_t *wrap) {
  int err;

  js_value_t *result;

  if (value == nil || value == [NSNull null]) {
    err = js_get_null(env, &result);
    assert(err == 0);
  } else if ([value isKindOfClass:[NSString class]]) {
    err = js_create_string_utf8(env, (const utf8_t *) [value UTF8String], -1, &result);
    assert(err == 0);
  } else if ([value isKindOfClass:[NSNumber class]]) {
    if (CFGetTypeID((__bridge CFTypeRef) value) == CFBooleanGetTypeID()) {
      err = js_get_boolean(env, [value boolValue], &result);
      assert(err == 0);
    } else {
      err = js_create_double(env, [value doubleValue], &result);
      assert(err == 0);
    }
  } else if ([value isKindOfClass:[NSValue class]] && strcmp([value objCType], @encode(CGRect)) == 0) {
    CGRect rect;
    [value getValue:&rect size:sizeof(rect)];

    const char *names[] = {"x", "y", "width", "height"};
    const double values[] = {rect.origin.x, rect.origin.y, rect.size.width, rect.size.height};

    result = bare_foundation__from_numbers(env, names, values, 4);
  } else if ([value isKindOfClass:[NSValue class]] && strcmp([value objCType], @encode(CGPoint)) == 0) {
    CGPoint point;
    [value getValue:&point size:sizeof(point)];

    const char *names[] = {"x", "y"};
    const double values[] = {point.x, point.y};

    result = bare_foundation__from_numbers(env, names, values, 2);
  } else if ([value isKindOfClass:[NSValue class]] && strcmp([value objCType], @encode(CGSize)) == 0) {
    CGSize size;
    [value getValue:&size size:sizeof(size)];

    const char *names[] = {"width", "height"};
    const double values[] = {size.width, size.height};

    result = bare_foundation__from_numbers(env, names, values, 2);
  } else if ([value isKindOfClass:[NSValue class]] && strcmp([value objCType], @encode(NSRange)) == 0) {
    NSRange range = [value rangeValue];

    const char *names[] = {"location", "length"};
    const double values[] = {range.location, range.length};

    result = bare_foundation__from_numbers(env, names, values, 2);
  } else if ([value isKindOfClass:[NSURL class]]) {
    js_value_t *global;
    err = js_get_global(env, &global);
    assert(err == 0);

    js_value_t *constructor;
    err = js_get_named_property(env, global, "URL", &constructor);
    assert(err == 0);

    js_value_t *href;
    err = js_create_string_utf8(env, (const utf8_t *) [value absoluteString].UTF8String, -1, &href);
    assert(err == 0);

    err = js_new_instance(env, constructor, 1, &href, &result);
    if (err < 0) return NULL;
  } else if ([value isKindOfClass:[NSArray class]]) {
    NSArray *array = value;

    err = js_create_array_with_length(env, array.count, &result);
    assert(err == 0);

    for (NSUInteger i = 0; i < array.count; i++) {
      js_value_t *element = bare_foundation__from_value(env, registry, array[i], wrap);

      if (element == NULL) return NULL;

      err = js_set_element(env, result, (uint32_t) i, element);
      assert(err == 0);
    }
  } else if ([value isKindOfClass:[NSDictionary class]]) {
    result = bare_foundation__from_dictionary(env, registry, value, wrap);
  } else {
    js_value_t *global;
    err = js_get_global(env, &global);
    assert(err == 0);

    js_value_t *tag = bare_foundation_bridge(env, registry, value);

    err = js_call_function(env, global, wrap, 1, &tag, &result);
    if (err < 0) return NULL;
  }

  return result;
}

// Keys that are not strings, which Foundation allows, are left out.
static js_value_t *
bare_foundation__from_dictionary(js_env_t *env, bare_foundation_registry_t *registry, NSDictionary *dictionary, js_value_t *wrap) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

  for (id key in dictionary) {
    if (![key isKindOfClass:[NSString class]]) continue;

    js_value_t *value = bare_foundation__from_value(env, registry, dictionary[key], wrap);

    if (value == NULL) return NULL;

    err = js_set_named_property(env, result, [key UTF8String], value);
    assert(err == 0);
  }

  return result;
}
