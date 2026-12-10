import { tag, handle, from, Handle, Wrapper, Dictionary } from 'bare-foundation-registry'

/** A notification, as an `NSNotification`. */
interface FoundationNotification {
  readonly name: string

  /** The object that posted the notification, wrapped as described in `Object`. */
  readonly object: Wrapper | null

  /** The values of `userInfo`, as JavaScript values where they have one. */
  readonly userInfo: Record<string, unknown> | null

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class FoundationNotification {
  static [from](handle: Handle): FoundationNotification

  /** `initWithName:object:userInfo:`. */
  constructor(name: string, object: Wrapper | null, userInfo: Dictionary | null)
}

export = FoundationNotification
