const binding = require('../binding')
const { adopt } = require('./handle')
const { toDictionary, toValue } = require('./values')
const FoundationAttributedString = require('./attributed-string')

module.exports = class FoundationMutableAttributedString extends FoundationAttributedString {
  // `initWithString:attributes:`, or `initWithString:` without attributes.
  _init(string, attributes = {}) {
    return binding.attributedStringInit(string, toDictionary(attributes, 'attributes'), true)
  }

  setAttributes(attributes, location, length) {
    binding.attributedStringSetAttributes(
      this._tag,
      toDictionary(attributes, 'attributes'),
      location,
      length
    )
    return this
  }

  addAttributes(attributes, location, length) {
    binding.attributedStringAddAttributes(
      this._tag,
      toDictionary(attributes, 'attributes'),
      location,
      length
    )
    return this
  }

  addAttribute(name, value, location, length) {
    binding.attributedStringAddAttribute(this._tag, name, ...toValue(value, name), location, length)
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
