const binding = require('../binding')
const registry = require('bare-foundation-registry')
const wrap = require('./wrap')
const { WRAP, wrapObject } = wrap

module.exports = exports = class FoundationRunLoop {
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
    throw new TypeError('RunLoop cannot be created, use mainRunLoop or currentRunLoop')
  }

  static get mainRunLoop() {
    return wrap(FoundationRunLoop, binding.runLoopMain())
  }

  static get currentRunLoop() {
    return wrap(FoundationRunLoop, binding.runLoopCurrent())
  }

  get currentMode() {
    return binding.runLoopCurrentMode(this._tag)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: FoundationRunLoop }
    }
  }
}

exports.Mode = {
  Default: binding.RUN_LOOP_MODE_DEFAULT,
  Common: binding.RUN_LOOP_MODE_COMMON
}
