import { tag, handle, from, Handle } from 'bare-foundation-registry'

/** Any object, as an `NSObject`. An object of a class that the module does not bind is wrapped as one. */
interface FoundationObject {
  readonly [tag]: number

  readonly [handle]: Handle
}

declare class FoundationObject {
  static [from](handle: Handle): FoundationObject

  /** `init`. */
  constructor()
}

export = FoundationObject
