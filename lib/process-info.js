const binding = require('../binding')
const registry = require('bare-foundation-registry')
const wrap = require('./wrap')
const { WRAP, wrapObject } = wrap

module.exports = exports = class FoundationProcessInfo {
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

  _init() {
    throw new TypeError('ProcessInfo cannot be created, use processInfo')
  }

  static get processInfo() {
    return wrap(FoundationProcessInfo, binding.processInfoProcessInfo())
  }

  get systemUptime() {
    return binding.processInfoSystemUptime(this._tag)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: FoundationProcessInfo }
    }
  }
}
