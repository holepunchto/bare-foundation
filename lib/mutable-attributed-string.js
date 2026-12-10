const binding = require('../binding')
const { adopt } = require('./handle')
const registry = require('bare-foundation-registry')
const FoundationAttributedString = require('./attributed-string')

module.exports = class FoundationMutableAttributedString extends FoundationAttributedString {
  // `initWithString:attributes:`, or `initWithString:` without attributes.
  _init(string, attributes = null) {
    return binding.attributedStringInit(
      string,
      registry.toNullableDictionary(binding, attributes, 'attributes'),
      true
    )
  }

  setAttributes(attributes, location, length) {
    binding.attributedStringSetAttributes(
      this._tag,
      registry.toNullableDictionary(binding, attributes, 'attributes'),
      location,
      length
    )
    return this
  }

  addAttributes(attributes, location, length) {
    binding.attributedStringAddAttributes(
      this._tag,
      registry.toDictionary(binding, attributes, 'attributes'),
      location,
      length
    )
    return this
  }

  addAttribute(name, value, location, length) {
    binding.attributedStringAddAttribute(
      this._tag,
      name,
      ...registry.toValue(binding, value, name),
      location,
      length
    )
    return this
  }

  removeAttribute(name, location, length) {
    binding.attributedStringRemoveAttribute(this._tag, name, location, length)
    return this
  }

  setAttributedString(attrString) {
    binding.attributedStringSetAttributedString(this._tag, adopt(attrString))
    return this
  }

  appendAttributedString(attrString) {
    binding.attributedStringAppendAttributedString(this._tag, adopt(attrString))
    return this
  }

  replaceCharactersInRangeWithString(location, length, string) {
    binding.attributedStringReplaceCharactersInRange(this._tag, location, length, string)
    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: FoundationMutableAttributedString },

      string: this.string
    }
  }
}
