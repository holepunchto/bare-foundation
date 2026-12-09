const test = require('brittle')
const {
  AttributedString,
  MutableAttributedString,
  Notification,
  NotificationCenter,
  Object,
  ProcessInfo,
  RunLoop,
  UndoManager,
  URLRequest
} = require('.')

test('the system uptime counts up from boot', (t) => {
  const info = ProcessInfo.processInfo

  t.is(ProcessInfo.processInfo, info, 'one wrapper for the process')

  const first = info.systemUptime

  t.ok(first > 0)
  t.ok(info.systemUptime >= first)
})

test('a class that Foundation only makes cannot be constructed', (t) => {
  t.exception.all(() => new ProcessInfo(), TypeError)
  t.exception.all(() => new RunLoop(), TypeError)
})

test('an observer gets the notifications posted for its name and object', (t) => {
  const center = new NotificationCenter()
  const object = new Object()
  const other = new Object()

  const received = []

  const observer = center.addObserverForName('test', object, null, (notification) => {
    received.push(notification)
  })

  center.postNotificationName('test', object)
  center.postNotificationName('test', other)
  center.postNotificationName('other', object)

  t.is(received.length, 1)
  t.is(received[0].name, 'test')
  t.is(received[0].object, object, 'the wrapper of the object')
  t.is(received[0].userInfo, null)

  center.removeObserver(observer)
  center.postNotificationName('test', object)

  t.is(received.length, 1, 'nothing after the observer is removed')
})

test('the object of a notification is wrapped as the class it is', (t) => {
  const center = new NotificationCenter()

  let object = null

  const observer = center.addObserverForName('test', null, null, (notification) => {
    object = notification.object
  })

  center.postNotificationName('test', NotificationCenter.defaultCenter)
  center.removeObserver(observer)

  t.is(object, NotificationCenter.defaultCenter)
  t.ok(object instanceof NotificationCenter)
})

test('the user info of a posted notification comes back as it went in', (t) => {
  const center = new NotificationCenter()
  const object = new Object()

  let userInfo = null

  center.addObserverForName('test', null, null, (notification) => {
    userInfo = notification.userInfo
  })

  center.postNotificationName('test', null, {
    string: 'hello',
    number: 4.5,
    boolean: true,
    nothing: null,
    url: new URL('https://example.com/'),
    array: [1, 'two', [3]],
    dictionary: { nested: { deeper: false } },
    object
  })

  t.is(userInfo.string, 'hello')
  t.is(userInfo.number, 4.5)
  t.is(userInfo.boolean, true)
  t.is(userInfo.nothing, null)
  t.is(userInfo.url.href, 'https://example.com/')
  t.alike(userInfo.array, [1, 'two', [3]])
  t.alike(userInfo.dictionary, { nested: { deeper: false } })
  t.is(userInfo.object, object, 'a wrapper, as itself')

  center.postNotificationName('test', null)

  t.is(userInfo, null, 'none when left out')

  t.exception.all(() => center.postNotificationName('test', null, 5), TypeError, 'not an object')
  t.exception.all(
    () => center.postNotificationName('test', null, { date: new Date() }),
    TypeError,
    'a value that does not cross'
  )
})

test('a notification is made with a name, an object and user info', (t) => {
  const object = new Object()

  const notification = new Notification('test', object, { count: 1 })

  t.is(notification.name, 'test')
  t.is(notification.object, object)
  t.alike(notification.userInfo, { count: 1 })

  t.is(new Notification('test', null, null).userInfo, null, 'without user info')

  t.exception.all(() => new Notification('test', null), TypeError, 'user info is required')
})

test('an observer of the wrong type throws', (t) => {
  const center = new NotificationCenter()

  t.exception.all(() => center.addObserverForName('test', null, null, 'block'), TypeError)
  t.exception.all(() => center.addObserverForName(5, null, null, () => {}), TypeError)
  t.exception.all(() => center.postNotificationName(null, null), TypeError)
})

test('a request is made for a URL', (t) => {
  const request = URLRequest.requestWithURL('https://example.com/a?b=c')

  t.ok(request.URL instanceof URL)
  t.is(request.URL.href, 'https://example.com/a?b=c')

  t.is(URLRequest.requestWithURL(new URL('https://example.com')).URL.href, 'https://example.com/')

  t.exception.all(() => URLRequest.requestWithURL('not a url'), 'not a URL')
  t.exception.all(() => URLRequest.requestWithURL(5), TypeError)
})

test('an attributed string keeps its attributes by name', (t) => {
  const object = new Object()

  const string = new MutableAttributedString('hello world', { NSKern: 2 })

  string.addAttribute('NSAttachment', object, 0, 5)
  string.addAttribute('NSLink', new URL('https://example.com/'), 6, 5)

  const { result: hello, effectiveRange } = string.attributesAtIndexEffectiveRange(0)

  t.is(hello.NSKern, 2, 'a number')
  t.is(hello.NSAttachment, object, 'an object, as its wrapper')
  t.alike(effectiveRange, { location: 0, length: 5 }, 'the range they cover')

  const { result: world } = string.attributesAtIndexEffectiveRange(6)

  t.ok(world.NSLink instanceof URL, 'a link is a URL')
  t.is(world.NSLink.href, 'https://example.com/')
  t.is(world.NSAttachment, undefined, 'only on its range')

  string.removeAttribute('NSKern', 0, string.length)

  t.is(string.attributesAtIndexEffectiveRange(0).result.NSKern, undefined, 'removed')

  t.exception.all(() => string.addAttribute('NSKern', undefined, 0, 1), TypeError, 'undefined')
  t.exception.all(() => string.addAttribute('NSKern', new Map(), 0, 1), TypeError, 'a map')
})

test('a mutable copy of an attributed string changes on its own', (t) => {
  const string = new AttributedString('hello world')
  const world = string.attributedSubstringFromRange(6, 5).mutableCopy()

  t.ok(world instanceof MutableAttributedString)

  world.appendAttributedString(new AttributedString('!'))

  t.is(world.string, 'world!')
  t.is(string.string, 'hello world', 'without changing the original')
})

test('an undo manager groups the changes it records', (t) => {
  const manager = new UndoManager()

  manager.groupsByEvent = false
  manager.beginUndoGrouping().beginUndoGrouping()

  t.is(manager.groupingLevel, 2)

  manager.endUndoGrouping().endUndoGrouping()

  t.is(manager.groupingLevel, 0)
})
