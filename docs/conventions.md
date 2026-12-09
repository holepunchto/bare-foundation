# Conventions

Each API maps to one Foundation API, under the same name, and does not combine calls or invent names. This document describes how Foundation's API is translated to JavaScript, and where it diverges.

## Classes

A class keeps its name without the `NS` prefix, so `NSNotificationCenter` is `NotificationCenter`.

```js
const { NotificationCenter, RunLoop } = require('bare-foundation')
```

A class property is a static property under its Foundation name, and so is an object that a class shares, such as the default notification center.

```js
NotificationCenter.defaultCenter
RunLoop.mainRunLoop
ProcessInfo.processInfo
```

An object lives as long as its wrapper, or as long as Foundation holds it, so nothing that manages memory is exposed.

An object of a class that the module does not bind, such as the object of a notification posted by another framework, is wrapped as the most specific class it does bind, which may be `Object`. Its wrapper can be passed to any addon that uses `bare-foundation-registry`, which can wrap it as its own class.

## Initializers

The constructor of a class is its designated initializer, with its arguments flattened as for a method, and where Foundation has `init`, the constructor takes no arguments for it.

```js
// init
const center = new NotificationCenter()

// initWithName:object:userInfo:
const notification = new Notification('name', null, { count: 1 })
```

A class with no initializer bound, such as `OperationQueue`, or one that Foundation only makes itself, such as `NSProcessInfo`, throws a `TypeError` when constructed.

## Properties

A property keeps its name and is a JavaScript property. A property whose getter Foundation names with `is` keeps the name of the property, not of the getter. A property that Foundation only reads is only read.

```js
RunLoop.mainRunLoop.currentMode
```

## Methods

A method is named after the first part of its selector, and its arguments keep their order. The labels of the other parts are dropped.

Selectors that share a first part share its name only where each extends the one before it, so the shorter ones are the longer ones with trailing arguments left out. Where they branch, each branch adds the label at which it leaves the others, and the selectors along a branch share that name in the same way. Selectors count across the class, its superclasses and its subclasses, so a binding added later never renames a method. Selectors Foundation has deprecated do not count, and nor do the accessors of a property, as a property is not a method.

An argument can be left out only where Foundation has a method without it. Foundation has `postNotificationName:object:` next to `postNotificationName:object:userInfo:`, so `postNotificationName` would take either, but `addObserverForName:object:queue:usingBlock:` always takes the queue.

```js
// addObserverForName:object:queue:usingBlock:
const observer = center.addObserverForName('name', null, null, (notification) => {})

// postNotificationName:object:
center.postNotificationName('name', null)
```

A block is a function argument in the same place. It is called on the thread of JavaScript, even when Foundation runs it on another thread, such as for a notification posted there. A block that throws cannot throw back into Foundation, so its error is reported as an uncaught exception, which Bare's `uncaughtException` event can catch.

An instance method that returns nothing in Foundation returns the object it was called on, so calls can be chained.

```js
center.removeObserver(observer).postNotificationName('name', null)
```

An argument of the wrong type throws a `TypeError` before Foundation is called. That includes an object of the wrong class, and `null` where Foundation does not take `nil`, which is wherever Swift's type for it is not optional.

```js
center.postNotificationName(null, null) // throws
```

## Values

Values that Foundation hands back cross like this:

- `nil` and `NSNull` are `null`.
- An `NSString` is a JavaScript string.
- An `NSURL` is a JavaScript `URL`, and a method that takes one also takes a string. A string that is not a URL throws, as `new URL()` does.
- An `NSNumber` is a number, or a boolean where it holds one.
- An `NSArray` is an array, and an `NSDictionary` with string keys is a plain object.
- An `NSValue` that holds a struct, such as an `NSRange` or a `CGRect`, is a plain object with the same field names.

Any other object is a wrapper, as described under Classes.

```js
notification.userInfo // { UIKeyboardFrameEndUserInfoKey: { x: 0, y: 500, width: 390, height: 344 } }
```

A value that goes into an `NSDictionary` or an `NSArray`, such as the `userInfo` of a notification or the attributes of an attributed string, crosses the same way back. A string, number or boolean crosses as itself, `null` as `NSNull`, a `URL` as an `NSURL`, an array as an `NSArray`, a plain object as an `NSDictionary`, and a wrapper from any addon that uses `bare-foundation-registry` as its object. So the attributes of a toolkit cross without this module knowing them, and the keys that a toolkit declares come from that toolkit. Any other value throws a `TypeError`.

```js
center.postNotificationName('name', null, { count: 1, url: new URL('https://example.com/') })

const string = new MutableAttributedString('Hello', { NSKern: 2 })

string.addAttribute('NSLink', new URL('https://example.com/'), 0, 5)
```

A name keeps Foundation's casing, acronyms included.

## Constants

The values of an enum are grouped under the class that Swift nests it in, as `Foundation.apinotes` gives it. The group is named after the enum without its prefix and the class name, cased as Foundation cases it. A value is named as Swift imports it, with its first letter in upper case. For most enums, that is the Objective-C name of the value without the name of the enum. So `NSRunLoopMode`, which Swift nests in `RunLoop`, is `RunLoop.Mode`, and `NSRunLoopCommonModes`, which Swift names `common`, is `RunLoop.Mode.Common`.

```js
// NSRunLoopCommonModes
RunLoop.Mode.Common
```

An enum that Swift does not nest in a class is exported by the module under its name. One that Foundation has on macOS alone, such as `NSRectEdge`, is `undefined` elsewhere.

```js
const { RectEdge } = require('bare-foundation')
```

## Divergences

Some parts of Foundation are left out:

- A struct cannot go into an `NSDictionary` or an `NSArray`, as a plain object there is always an `NSDictionary`. So a struct that Foundation hands back, such as the `CGRect` in the `userInfo` of a keyboard notification, comes back as an `NSDictionary` when it is passed on.
