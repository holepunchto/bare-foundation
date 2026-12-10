const binding = require('../binding')
const registry = require('bare-foundation-registry')
const { WRAP, wrapObject } = require('./wrap')

const RANGE = 0
const POINT = 1
const SIZE = 2
const RECT = 3

module.exports = exports = class FoundationValue {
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
    throw new TypeError('Value cannot be constructed')
  }

  static valueWithRange(location, length) {
    return wrapObject(binding.valueWith(RANGE, location, length))
  }

  get rangeValue() {
    return binding.valueGet(this._tag, RANGE)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: FoundationValue }
    }
  }
}

// Values of the geometry structs are made by Foundation on macOS and by UIKit
// on iOS, each under names of its own.
if (Bare.platform === 'darwin') {
  exports.valueWithPoint = function valueWithPoint(x, y) {
    return wrapObject(binding.valueWith(POINT, x, y))
  }

  exports.valueWithSize = function valueWithSize(width, height) {
    return wrapObject(binding.valueWith(SIZE, width, height))
  }

  exports.valueWithRect = function valueWithRect(x, y, width, height) {
    return wrapObject(binding.valueWith(RECT, x, y, width, height))
  }

  getter('pointValue', POINT)
  getter('sizeValue', SIZE)
  getter('rectValue', RECT)
} else {
  exports.valueWithCGPoint = function valueWithCGPoint(x, y) {
    return wrapObject(binding.valueWith(POINT, x, y))
  }

  exports.valueWithCGSize = function valueWithCGSize(width, height) {
    return wrapObject(binding.valueWith(SIZE, width, height))
  }

  exports.valueWithCGRect = function valueWithCGRect(x, y, width, height) {
    return wrapObject(binding.valueWith(RECT, x, y, width, height))
  }

  getter('CGPointValue', POINT)
  getter('CGSizeValue', SIZE)
  getter('CGRectValue', RECT)
}

function getter(name, kind) {
  Object.defineProperty(exports.prototype, name, {
    get() {
      return binding.valueGet(this._tag, kind)
    },
    configurable: true
  })
}
