import { tag, handle, from, Handle } from 'bare-foundation-registry'

/** A queue of operations, as an `NSOperationQueue`. */
interface FoundationOperationQueue {
  readonly [tag]: number

  readonly [handle]: Handle
}

declare class FoundationOperationQueue {
  static [from](handle: Handle): FoundationOperationQueue

  /** Throws a `TypeError`, as no initializer is bound. */
  protected constructor()

  static readonly mainQueue: FoundationOperationQueue

  /** The queue of the operation that is running, or `null` outside one. */
  static readonly currentQueue: FoundationOperationQueue | null
}

export = FoundationOperationQueue
