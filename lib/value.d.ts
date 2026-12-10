import { tag, handle, from, Handle } from 'bare-foundation-registry'

/**
 * A struct held as an object, as an `NSValue`, so that it can go into an `NSDictionary` or an
 * `NSArray`. A value that Foundation hands back crosses as a plain object instead.
 */
interface FoundationValue {
  readonly rangeValue: { location: number; length: number }

  /** macOS only. */
  readonly pointValue?: { x: number; y: number }

  /** macOS only. */
  readonly sizeValue?: { width: number; height: number }

  /** macOS only. */
  readonly rectValue?: { x: number; y: number; width: number; height: number }

  /** iOS only, from UIKit. */
  readonly CGPointValue?: { x: number; y: number }

  /** iOS only, from UIKit. */
  readonly CGSizeValue?: { width: number; height: number }

  /** iOS only, from UIKit. */
  readonly CGRectValue?: { x: number; y: number; width: number; height: number }

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class FoundationValue {
  static [from](handle: Handle): FoundationValue

  protected constructor()

  static valueWithRange(location: number, length: number): FoundationValue

  /** macOS only. */
  static valueWithPoint?: (x: number, y: number) => FoundationValue

  /** macOS only. */
  static valueWithSize?: (width: number, height: number) => FoundationValue

  /** macOS only. */
  static valueWithRect?: (x: number, y: number, width: number, height: number) => FoundationValue

  /** iOS only, from UIKit. */
  static valueWithCGPoint?: (x: number, y: number) => FoundationValue

  /** iOS only, from UIKit. */
  static valueWithCGSize?: (width: number, height: number) => FoundationValue

  /** iOS only, from UIKit. */
  static valueWithCGRect?: (x: number, y: number, width: number, height: number) => FoundationValue
}

export = FoundationValue
