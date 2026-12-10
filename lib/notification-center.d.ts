import { tag, handle, from, Handle, Wrapper, Dictionary } from 'bare-foundation-registry'
import FoundationNotification = require('./notification')
import FoundationObject = require('./object')
import FoundationOperationQueue = require('./operation-queue')

/** Delivers notifications, as an `NSNotificationCenter`. */
interface FoundationNotificationCenter {
  /**
   * `addObserverForName:object:queue:usingBlock:`. A notification is delivered to `block` on the
   * thread of JavaScript, wherever it was posted. Returns the observer that `removeObserver()` takes.
   */
  addObserverForName(
    name: string | null,
    object: Wrapper | null,
    queue: FoundationOperationQueue | null,
    block: (notification: FoundationNotification) => void
  ): FoundationObject

  removeObserver(observer: FoundationObject): this

  /** `postNotificationName:object:userInfo:`, or `postNotificationName:object:` without `userInfo`. */
  postNotificationName(name: string, object: Wrapper | null, userInfo?: Dictionary | null): this

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class FoundationNotificationCenter {
  static [from](handle: Handle): FoundationNotificationCenter

  /** `init`. */
  constructor()

  static readonly defaultCenter: FoundationNotificationCenter
}

export = FoundationNotificationCenter
