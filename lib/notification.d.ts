import { tag, handle, Handle, Wrapper } from 'bare-foundation-registry'
import { Dictionary } from './values'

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
  /** `initWithName:object:userInfo:`. */
  constructor(name: string, object: Wrapper | null, userInfo: Dictionary | null)
}

export = FoundationNotification
