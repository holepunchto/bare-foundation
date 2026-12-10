const binding = require('../binding')
const registry = require('bare-foundation-registry')
const { WRAP, wrapObject } = require('./wrap')
const { adopt } = require('./handle')

module.exports = exports = class FoundationNotification {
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

  // `initWithName:object:userInfo:`.
  _init(name, object, userInfo) {
    return binding.notificationInit(
      name,
      adopt(object),
      registry.toNullableDictionary(binding, userInfo, 'userInfo')
    )
  }

  get name() {
    return binding.notificationName(this._tag)
  }

  get object() {
    return wrapObject(binding.notificationObject(this._tag))
  }

  get userInfo() {
    return binding.notificationUserInfo(this._tag, wrapObject)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: FoundationNotification }
    }
  }
}
