#pragma once

#import <assert.h>
#import <js.h>
#import <stdlib.h>

#import <Foundation/Foundation.h>

#import "registry.h"
#import "values.h"

static js_value_t *
bare_foundation_url_request_request_with_url(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  js_value_type_t type;
  err = js_typeof(env, argv[0], &type);
  assert(err == 0);

  if (type != js_string) {
    err = js_throw_type_errorf(env, NULL, "Expected a URL for 'URL'");
    assert(err == 0);

    return NULL;
  }

  size_t len;
  err = js_get_value_string_utf8(env, argv[0], NULL, 0, &len);
  assert(err == 0);

  utf8_t *data = malloc(len + 1);

  err = js_get_value_string_utf8(env, argv[0], data, len + 1, NULL);
  assert(err == 0);

  js_value_t *result;

  @autoreleasepool {
    NSString *string = [[[NSString alloc] initWithBytesNoCopy:data length:len encoding:NSUTF8StringEncoding freeWhenDone:YES] autorelease];

    NSURL *url = [NSURL URLWithString:string];

    // Foundation parses fewer URLs than `URL` does before macOS 14 and iOS 17.
    if (url == nil) {
      err = js_throw_type_errorf(env, NULL, "Foundation cannot parse the URL for 'URL'");
      assert(err == 0);

      return NULL;
    }

    result = bare_foundation_bridge(env, registry, [NSURLRequest requestWithURL:url]);
  }

  return result;
}

static js_value_t *
bare_foundation_url_request_url(js_env_t *env, js_callback_info_t *info) {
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
    result = bare_foundation_from_string(env, ((__bridge NSURLRequest *) handle).URL.absoluteString);
  }

  return result;
}
