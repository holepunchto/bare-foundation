import { tag, handle, from, Handle } from 'bare-foundation-registry'

/** A loop that runs the work of a thread, as an `NSRunLoop`. */
interface FoundationRunLoop {
  readonly [tag]: number

  readonly [handle]: Handle

  /** The `Mode` the loop is running in, or `null` while it is not running. */
  readonly currentMode: string | null
}

declare class FoundationRunLoop {
  static [from](handle: Handle): FoundationRunLoop

  /** Throws a `TypeError`. There is only `mainRunLoop` and `currentRunLoop`. */
  protected constructor()

  /** The loop of the main thread. */
  static readonly mainRunLoop: FoundationRunLoop

  /** The loop of the calling thread. */
  static readonly currentRunLoop: FoundationRunLoop

  /** The modes a loop runs in, as `NSRunLoopMode` values. */
  static readonly Mode: {
    readonly Default: string
    /** The modes marked as common, which is where most sources are added. */
    readonly Common: string
  }
}

export = FoundationRunLoop
