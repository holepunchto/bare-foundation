# bare-foundation

Foundation bindings for Bare.

The module wraps Foundation objects in JavaScript classes. Each wrapper is registered with `bare-foundation-registry`, so you can pass it to any other addon that uses the registry. Each API maps to one Foundation API under the same name, as [`docs/conventions.md`](docs/conventions.md) describes.

```
npm i bare-foundation
```

## Usage

### Getting a run loop

`RunLoop` wraps an `NSRunLoop`. You cannot create one yourself. Instead, ask for the loop of the main thread or the loop of the thread you are on:

```js
const { RunLoop } = require('bare-foundation')

const main = RunLoop.mainRunLoop
const current = RunLoop.currentRunLoop
```

### Checking the mode of a run loop

A run loop runs in one mode at a time. `currentMode` tells you which one, or `null` if the loop is not running:

```js
if (RunLoop.mainRunLoop.currentMode === RunLoop.Mode.Default) {
  // The main loop is running in the default mode
}
```

The modes are in `RunLoop.Mode`:

- `DEFAULT` is the mode a loop usually runs in.
- `COMMON` stands for all modes marked as common, which is where most sources are added.

### Passing a run loop to another addon

A run loop is a Foundation object like any other, so another addon can take it through `bare-foundation-registry`:

```js
const binding = require('./binding')
const registry = require('bare-foundation-registry')
const { RunLoop } = require('bare-foundation')

binding.scheduleIn(registry.adopt(binding, RunLoop.mainRunLoop))
```

### Observing notifications

`NotificationCenter` wraps an `NSNotificationCenter`. Add an observer for a notification name, and optionally for the object that posts it. The block is called with a `Notification`, on the thread of JavaScript:

```js
const { NotificationCenter } = require('bare-foundation')

const center = NotificationCenter.defaultCenter

const observer = center.addObserverForName(
  'UIKeyboardWillChangeFrameNotification',
  null,
  null,
  (notification) => {
    const { x, y, width, height } = notification.userInfo.UIKeyboardFrameEndUserInfoKey
  }
)
```

Remove the observer to stop observing:

```js
center.removeObserver(observer)
```

The values of `userInfo` become JavaScript values where they have one, as the conventions describe. To post a notification with `userInfo` of your own, pass it last:

```js
center.postNotificationName('MyNotification', null, { count: 1 })
```

### Making an attributed string

`AttributedString` and `MutableAttributedString` wrap `NSAttributedString` and `NSMutableAttributedString`. Attributes are keyed by name, and a value can be a string, number, boolean, `URL`, or the wrapper of an object from any addon that uses the registry, such as a font or a color of a toolkit:

```js
const { MutableAttributedString } = require('bare-foundation')

const string = new MutableAttributedString('Hello world', { NSKern: 2 })

string.addAttribute('NSLink', new URL('https://example.com/'), 6, 5)

const { result, effectiveRange } = string.attributesAtIndexEffectiveRange(6)
```

A toolkit that shows attributed text hands back these same classes.

## License

Apache-2.0
