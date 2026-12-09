import { Wrapper } from 'bare-foundation-registry'

/**
 * A value that crosses into Foundation. A `URL` becomes an `NSURL`, an array an `NSArray`, a plain
 * object an `NSDictionary`, `null` an `NSNull`, and a wrapper from any addon its object.
 */
export type Value = string | number | boolean | null | URL | Wrapper | Value[] | Dictionary

/** An `NSDictionary` with string keys. */
export interface Dictionary {
  [key: string]: Value
}
