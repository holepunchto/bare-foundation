#import <assert.h>
#import <bare.h>
#import <js.h>

#import "lib/attributed-string.h"
#import "lib/notification-center.h"
#import "lib/notification.h"
#import "lib/object.h"
#import "lib/operation-queue.h"
#import "lib/process-info.h"
#import "lib/run-loop.h"
#import "lib/undo-manager.h"
#import "lib/url-request.h"
#import "lib/value.h"

static js_value_t *
bare_foundation_exports(js_env_t *env, js_value_t *exports) {
  int err;

  bare_foundation_registry_t *registry = bare_foundation_registry_create(env, exports);

#define V(name, fn) \
  { \
    js_value_t *val; \
    err = js_create_function(env, name, -1, fn, registry, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

  V("claim", bare_foundation_claim)
  V("wrapper", bare_foundation_wrapper)
  V("registrySize", bare_foundation_registry_size)
  V("handle", bare_foundation_handle)
  V("adopt", bare_foundation_adopt)

  V("objectInit", bare_foundation_object_init)
  V("objectWrappedClass", bare_foundation_object_wrapped_class)

  V("notificationCenterInit", bare_foundation_notification_center_init)
  V("notificationCenterDefaultCenter", bare_foundation_notification_center_default_center)
  V("notificationCenterAddObserverForName", bare_foundation_notification_center_add_observer_for_name)
  V("notificationCenterRemoveObserver", bare_foundation_notification_center_remove_observer)
  V("notificationCenterPostNotificationName", bare_foundation_notification_center_post_notification_name)

  V("notificationInit", bare_foundation_notification_init)
  V("notificationName", bare_foundation_notification_name)
  V("notificationObject", bare_foundation_notification_object)
  V("notificationUserInfo", bare_foundation_notification_user_info)

  V("operationQueueMainQueue", bare_foundation_operation_queue_main_queue)
  V("operationQueueCurrentQueue", bare_foundation_operation_queue_current_queue)

  V("urlRequestRequestWithURL", bare_foundation_url_request_request_with_url)
  V("urlRequestURL", bare_foundation_url_request_url)

  V("processInfoProcessInfo", bare_foundation_process_info_process_info)
  V("processInfoSystemUptime", bare_foundation_process_info_system_uptime)

  V("runLoopMain", bare_foundation_run_loop_main)
  V("runLoopCurrent", bare_foundation_run_loop_current)
  V("runLoopCurrentMode", bare_foundation_run_loop_current_mode)

  V("attributedStringInit", bare_foundation_attributed_string_init)
  V("attributedStringString", bare_foundation_attributed_string_string)
  V("attributedStringLength", bare_foundation_attributed_string_length)
  V("attributedStringAttributesAtIndex", bare_foundation_attributed_string_attributes_at_index)
  V("attributedStringSetAttributes", bare_foundation_attributed_string_set_attributes)
  V("attributedStringAddAttributes", bare_foundation_attributed_string_add_attributes)
  V("attributedStringRemoveAttribute", bare_foundation_attributed_string_remove_attribute)
  V("attributedStringAddAttribute", bare_foundation_attributed_string_add_attribute)
  V("attributedStringSetAttributedString", bare_foundation_attributed_string_set_attributed_string)
  V("attributedStringAppendAttributedString", bare_foundation_attributed_string_append_attributed_string)
  V("attributedStringReplaceCharactersInRange", bare_foundation_attributed_string_replace_characters_in_range)
  V("attributedStringAttributedSubstringFromRange", bare_foundation_attributed_string_attributed_substring_from_range)
  V("attributedStringMutableCopy", bare_foundation_attributed_string_mutable_copy)

  V("valueWith", bare_foundation_value_with)
  V("valueGet", bare_foundation_value_get)

  V("undoManagerInit", bare_foundation_undo_manager_init)
  V("undoManagerCanUndo", bare_foundation_undo_manager_can_undo)
  V("undoManagerCanRedo", bare_foundation_undo_manager_can_redo)
  V("undoManagerUndoing", bare_foundation_undo_manager_undoing)
  V("undoManagerRedoing", bare_foundation_undo_manager_redoing)
  V("undoManagerUndoRegistrationEnabled", bare_foundation_undo_manager_undo_registration_enabled)
  V("undoManagerGroupsByEvent", bare_foundation_undo_manager_groups_by_event)
  V("undoManagerLevelsOfUndo", bare_foundation_undo_manager_levels_of_undo)
  V("undoManagerUndoActionName", bare_foundation_undo_manager_undo_action_name)
  V("undoManagerRedoActionName", bare_foundation_undo_manager_redo_action_name)
  V("undoManagerUndoMenuItemTitle", bare_foundation_undo_manager_undo_menu_item_title)
  V("undoManagerRedoMenuItemTitle", bare_foundation_undo_manager_redo_menu_item_title)
  V("undoManagerGroupingLevel", bare_foundation_undo_manager_grouping_level)
  V("undoManagerUndo", bare_foundation_undo_manager_undo)
  V("undoManagerRedo", bare_foundation_undo_manager_redo)
  V("undoManagerUndoNestedGroup", bare_foundation_undo_manager_undo_nested_group)
  V("undoManagerBeginUndoGrouping", bare_foundation_undo_manager_begin_undo_grouping)
  V("undoManagerEndUndoGrouping", bare_foundation_undo_manager_end_undo_grouping)
  V("undoManagerRemoveAllActions", bare_foundation_undo_manager_remove_all_actions)
  V("undoManagerDisableUndoRegistration", bare_foundation_undo_manager_disable_undo_registration)
  V("undoManagerEnableUndoRegistration", bare_foundation_undo_manager_enable_undo_registration)
  V("undoManagerSetActionName", bare_foundation_undo_manager_set_action_name)
#undef V

#if TARGET_OS_OSX
#define V(name, value) \
  { \
    js_value_t *val; \
    err = js_create_int32(env, (int32_t) (value), &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

  V("RECT_EDGE_MIN_X", NSRectEdgeMinX)
  V("RECT_EDGE_MIN_Y", NSRectEdgeMinY)
  V("RECT_EDGE_MAX_X", NSRectEdgeMaxX)
  V("RECT_EDGE_MAX_Y", NSRectEdgeMaxY)
#undef V
#endif

#define S(name, string) \
  { \
    err = js_set_named_property(env, exports, name, bare_foundation_from_string(env, string)); \
    assert(err == 0); \
  }

  S("RUN_LOOP_MODE_DEFAULT", NSDefaultRunLoopMode)
  S("RUN_LOOP_MODE_COMMON", NSRunLoopCommonModes)
#undef S

  return exports;
}

BARE_MODULE(bare_foundation, bare_foundation_exports)
