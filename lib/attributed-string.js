const binding = require('../binding')
const registry = require('bare-foundation-registry')
const wrap = require('./wrap')
const { WRAP, wrapObject } = wrap

module.exports = exports = class FoundationAttributedString {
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

  // An attributed string that another addon returns, as the most specific
  // class this module binds.
  static [registry.from](handle) {
    return wrapObject(binding.adopt(handle))
  }

  // `initWithString:attributes:`, or `initWithString:` without attributes.
  _init(string, attributes = null) {
    return binding.attributedStringInit(
      string,
      registry.toNullableDictionary(binding, attributes, 'attributes'),
      false
    )
  }

  get string() {
    return binding.attributedStringString(this._tag)
  }

  get length() {
    return binding.attributedStringLength(this._tag)
  }

  // `attributesAtIndex:effectiveRange:`, with the range that the out parameter
  // gives.
  attributesAtIndexEffectiveRange(location) {
    return binding.attributedStringAttributesAtIndex(this._tag, location, wrapObject)
  }

  attributedSubstringFromRange(location, length) {
    return wrapObject(
      binding.attributedStringAttributedSubstringFromRange(this._tag, location, length)
    )
  }

  mutableCopy() {
    return wrapObject(binding.attributedStringMutableCopy(this._tag))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: FoundationAttributedString },

      string: this.string
    }
  }
}
