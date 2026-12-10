const binding = require('../binding')
const registry = require('bare-foundation-registry')
const { adopt } = require('./handle')
const callback = require('./callback')
const wrap = require('./wrap')
const { WRAP, wrapObject } = wrap
const FoundationNotification = require('./notification')

module.exports = exports = class FoundationNotificationCenter {
  constructor(...args) {
    const tag = args[0] === WRAP ? args[1] : null

    this._tag = tag === null ? this._init(...args) : tag

    this._token = binding.claim(this._tag, this)
  }

  get [registry.tag]() {
    return this._tag
  }

  get [registry.handle]() {
    return binding.handle(this._tag)
  }

  static [registry.from](handle) {
    return wrapObject(binding.adopt(handle))
  }

  // `init`.
  _init() {
    return binding.notificationCenterInit()
  }

  static get defaultCenter() {
    return wrap(FoundationNotificationCenter, binding.notificationCenterDefaultCenter())
  }

  // `addObserverForName:object:queue:usingBlock:`. The observer that it returns
  // is what `removeObserver()` takes.
  addObserverForName(name, object, queue, block) {
    return wrapObject(
      binding.notificationCenterAddObserverForName(
        this._tag,
        name,
        adopt(object),
        adopt(queue),
        callback(block, (notification) => [wrap(FoundationNotification, notification)])
      )
    )
  }

  removeObserver(observer) {
    binding.notificationCenterRemoveObserver(this._tag, adopt(observer))
    return this
  }

  // `postNotificationName:object:userInfo:`, or `postNotificationName:object:`
  // without `userInfo`.
  postNotificationName(name, object, userInfo = null) {
    binding.notificationCenterPostNotificationName(
      this._tag,
      name,
      adopt(object),
      registry.toNullableDictionary(binding, userInfo, 'userInfo')
    )
    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: FoundationNotificationCenter }
    }
  }
}
