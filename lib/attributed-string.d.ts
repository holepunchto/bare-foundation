import { tag, handle, from, Handle } from 'bare-foundation-registry'
import { Dictionary } from './values'
import FoundationMutableAttributedString = require('./mutable-attributed-string')

/** An attributed string, as an `NSAttributedString`. */
interface FoundationAttributedString {
  readonly string: string

  readonly length: number

  /**
   * `attributesAtIndex:effectiveRange:`. The attributes of the character at `location`, and the
   * range they cover. An object that has no JavaScript value comes back as a wrapper of this module.
   */
  attributesAtIndexEffectiveRange(location: number): {
    result: Record<string, unknown>
    effectiveRange: { location: number; length: number }
  }

  attributedSubstringFromRange(location: number, length: number): FoundationAttributedString

  mutableCopy(): FoundationMutableAttributedString

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class FoundationAttributedString {
  /** `initWithString:attributes:`, or `initWithString:` without attributes. */
  constructor(string: string, attributes?: FoundationAttributedString.Attributes)

  static [from](handle: Handle): FoundationAttributedString
}

declare namespace FoundationAttributedString {
  /** Attributes by their `NSAttributedStringKey`, which cross as any dictionary does. */
  export type Attributes = Dictionary
}

export = FoundationAttributedString
