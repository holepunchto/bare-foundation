const binding = require('../binding')
const registry = require('bare-foundation-registry')
const { WRAP, wrapObject } = require('./wrap')

module.exports = exports = class FoundationObject {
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

  // An object that another addon returns, wrapped as the most specific class
  // the module binds.
  static [registry.from](handle) {
    return wrapObject(binding.adopt(handle))
  }

  // `init`.
  _init() {
    return binding.objectInit()
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: FoundationObject }
    }
  }
}
