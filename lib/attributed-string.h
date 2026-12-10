#pragma once

#import <assert.h>
#import <bare.h>
#import <js.h>

#import <Foundation/Foundation.h>

#import "bridging.h"
#import "registry.h"
#import "values.h"

static js_value_t *
bare_foundation_attributed_string_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 3);

  bool is_mutable;
  if (!bare_foundation__read_bool(env, argv[2], "isMutable", &is_mutable)) return NULL;

  js_value_t *result;

  @autoreleasepool {
    NSString *string;
    if (!bare_foundation__read_string(env, argv[0], "string", &string)) return NULL;

    NSDictionary<NSAttributedStringKey, id> *attributes;
    if (bare_foundation_read_nullable_dictionary(env, registry, argv[1], &attributes) < 0) return NULL;

    Class cls = is_mutable ? NSMutableAttributedString.class : NSAttributedString.class;

    NSAttributedString *handle = [[[cls alloc] initWithString:string attributes:attributes] autorelease];

    result = bare_foundation_bridge(env, registry, handle);
  }

  return result;
}

static js_value_t *
bare_foundation_attributed_string_string(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    NSAttributedString *attributed_string = (__bridge NSAttributedString *) handle;

    result = bare_foundation_from_string(env, attributed_string.string);
  }

  return result;
}

static js_value_t *
bare_foundation_attributed_string_length(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    NSAttributedString *attributed_string = (__bridge NSAttributedString *) handle;

    err = js_create_int32(env, attributed_string.length, &result);
    assert(err == 0);
  }

  return result;
}

static js_value_t *
bare_foundation_attributed_string_attributes_at_index(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 3);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  js_value_t *result = NULL;

  int32_t location;
  if (!bare_foundation__read_int32(env, argv[1], "location", &location)) return NULL;

  @autoreleasepool {
    NSAttributedString *attributed_string = (__bridge NSAttributedString *) handle;

    NSRange range;

    NSDictionary<NSAttributedStringKey, id> *attributes = [attributed_string attributesAtIndex:location effectiveRange:&range];

    js_value_t *dictionary = bare_foundation_from_dictionary(env, registry, attributes, argv[2]);

    if (dictionary == NULL) return NULL;

    err = js_create_object(env, &result);
    assert(err == 0);

    err = js_set_named_property(env, result, "result", dictionary);
    assert(err == 0);

    err = js_set_named_property(env, result, "effectiveRange", bare_foundation__from_range(env, range));
    assert(err == 0);
  }

  return result;
}

static js_value_t *
bare_foundation_attributed_string_set_attributes(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 4;
  js_value_t *argv[4];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 4);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  int32_t location;
  if (!bare_foundation__read_int32(env, argv[2], "location", &location)) return NULL;

  int32_t length;
  if (!bare_foundation__read_int32(env, argv[3], "length", &length)) return NULL;

  @autoreleasepool {
    NSDictionary<NSAttributedStringKey, id> *attributes;
    if (bare_foundation_read_nullable_dictionary(env, registry, argv[1], &attributes) < 0) return NULL;

    NSMutableAttributedString *attributed_string = (__bridge NSMutableAttributedString *) handle;

    [attributed_string setAttributes:attributes range:NSMakeRange(location, length)];
  }

  return NULL;
}

static js_value_t *
bare_foundation_attributed_string_add_attributes(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 4;
  js_value_t *argv[4];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 4);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  int32_t location;
  if (!bare_foundation__read_int32(env, argv[2], "location", &location)) return NULL;

  int32_t length;
  if (!bare_foundation__read_int32(env, argv[3], "length", &length)) return NULL;

  @autoreleasepool {
    NSDictionary<NSAttributedStringKey, id> *attributes;
    if (bare_foundation_read_dictionary(env, registry, argv[1], &attributes) < 0) return NULL;

    NSMutableAttributedString *attributed_string = (__bridge NSMutableAttributedString *) handle;

    [attributed_string addAttributes:attributes range:NSMakeRange(location, length)];
  }

  return NULL;
}

static js_value_t *
bare_foundation_attributed_string_remove_attribute(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 4;
  js_value_t *argv[4];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 4);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  js_value_t *result = NULL;

  int32_t location;
  if (!bare_foundation__read_int32(env, argv[2], "location", &location)) return NULL;

  int32_t length;
  if (!bare_foundation__read_int32(env, argv[3], "length", &length)) return NULL;

  @autoreleasepool {
    NSAttributedStringKey name;
    if (!bare_foundation__read_string(env, argv[1], "name", &name)) return NULL;

    NSMutableAttributedString *attributed_string = (__bridge NSMutableAttributedString *) handle;

    [attributed_string removeAttribute:name range:NSMakeRange(location, length)];
  }

  return result;
}

static js_value_t *
bare_foundation_attributed_string_append_attributed_string(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 2);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  void *other_handle;
  if (bare_foundation_read_type(env, registry, argv[1], "other", [NSAttributedString class], &other_handle) < 0) return NULL;

  NSAttributedString *other = (__bridge NSAttributedString *) other_handle;

  @autoreleasepool {
    NSMutableAttributedString *attributed_string = (__bridge NSMutableAttributedString *) handle;

    [attributed_string appendAttributedString:other];
  }

  return NULL;
}

static js_value_t *
bare_foundation_attributed_string_replace_characters_in_range(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 4;
  js_value_t *argv[4];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 4);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  int32_t location;
  if (!bare_foundation__read_int32(env, argv[1], "location", &location)) return NULL;

  int32_t length;
  if (!bare_foundation__read_int32(env, argv[2], "length", &length)) return NULL;

  @autoreleasepool {
    NSString *string;
    if (!bare_foundation__read_string(env, argv[3], "string", &string)) return NULL;

    NSMutableAttributedString *attributed_string = (__bridge NSMutableAttributedString *) handle;

    [attributed_string replaceCharactersInRange:NSMakeRange(location, length) withString:string];
  }

  return NULL;
}

static js_value_t *
bare_foundation_attributed_string_attributed_substring_from_range(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 3);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  int32_t location;
  if (!bare_foundation__read_int32(env, argv[1], "location", &location)) return NULL;

  int32_t length;
  if (!bare_foundation__read_int32(env, argv[2], "length", &length)) return NULL;

  js_value_t *result;

  @autoreleasepool {
    NSAttributedString *attributed_string = (__bridge NSAttributedString *) handle;

    NSAttributedString *substring = [attributed_string attributedSubstringFromRange:NSMakeRange(location, length)];

    result = bare_foundation_bridge(env, registry, substring);
  }

  return result;
}

static js_value_t *
bare_foundation_attributed_string_mutable_copy(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    NSAttributedString *attributed_string = (__bridge NSAttributedString *) handle;

    result = bare_foundation_bridge(env, registry, [[attributed_string mutableCopy] autorelease]);
  }

  return result;
}

static js_value_t *
bare_foundation_attributed_string_add_attribute(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 6;
  js_value_t *argv[6];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 6);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  @autoreleasepool {
    NSAttributedStringKey name;
    if (!bare_foundation__read_string(env, argv[1], "name", &name)) return NULL;

    id value;
    if (bare_foundation_read_value(env, registry, argv[2], argv[3], name.UTF8String ?: "", &value) < 0) return NULL;

    int32_t location;
    if (!bare_foundation__read_int32(env, argv[4], "location", &location)) return NULL;

    int32_t length;
    if (!bare_foundation__read_int32(env, argv[5], "length", &length)) return NULL;

    NSMutableAttributedString *attributed_string = (__bridge NSMutableAttributedString *) handle;

    [attributed_string addAttribute:name value:value range:NSMakeRange(location, length)];
  }

  return NULL;
}

static js_value_t *
bare_foundation_attributed_string_set_attributed_string(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 2);

  void *handle;
  if (bare_foundation_read_tag(env, registry, argv[0], "handle", &handle) < 0) return NULL;

  js_value_t *result = NULL;

  void *other;
  if (bare_foundation_read_type(env, registry, argv[1], "attrString", [NSAttributedString class], &other) < 0) return NULL;

  @autoreleasepool {
    NSMutableAttributedString *attributed_string = (__bridge NSMutableAttributedString *) handle;

    [attributed_string setAttributedString:(__bridge NSAttributedString *) other];
  }

  return result;
}
