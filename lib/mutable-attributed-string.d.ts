import { from, Handle, Wrapper, Value } from 'bare-foundation-registry'
import FoundationAttributedString = require('./attributed-string')

/** An attributed string that can change, as an `NSMutableAttributedString`. */
interface FoundationMutableAttributedString extends FoundationAttributedString {
  setAttributes(
    attributes: FoundationAttributedString.Attributes | null,
    location: number,
    length: number
  ): this

  addAttributes(
    attributes: FoundationAttributedString.Attributes,
    location: number,
    length: number
  ): this

  addAttribute(name: string, value: Value, location: number, length: number): this

  removeAttribute(name: string, location: number, length: number): this

  /** The attributed string can come from another addon. */
  setAttributedString(attrString: Wrapper): this

  /** The attributed string can come from another addon. */
  appendAttributedString(attrString: Wrapper): this

  replaceCharactersInRangeWithString(location: number, length: number, string: string): this
}

declare class FoundationMutableAttributedString extends FoundationAttributedString {
  static [from](handle: Handle): FoundationMutableAttributedString
}

export = FoundationMutableAttributedString
