const binding = require('../binding')
const registry = require('bare-foundation-registry')
const wrap = require('./wrap')
const { WRAP, wrapObject } = wrap

module.exports = exports = class FoundationOperationQueue {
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
    throw new TypeError('OperationQueue cannot be created')
  }

  static get mainQueue() {
    return wrap(FoundationOperationQueue, binding.operationQueueMainQueue())
  }

  static get currentQueue() {
    return wrap(FoundationOperationQueue, binding.operationQueueCurrentQueue())
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: FoundationOperationQueue }
    }
  }
}
