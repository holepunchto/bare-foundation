import { tag, handle, from, Handle } from 'bare-foundation-registry'

/** The process and the system it runs on, as an `NSProcessInfo`. */
interface FoundationProcessInfo {
  readonly [tag]: number

  readonly [handle]: Handle

  /** Seconds since the system started, not counting sleep. */
  readonly systemUptime: number
}

declare class FoundationProcessInfo {
  static [from](handle: Handle): FoundationProcessInfo

  /** Throws a `TypeError`. There is only `processInfo`. */
  protected constructor()

  /** The process of the caller. */
  static readonly processInfo: FoundationProcessInfo
}

export = FoundationProcessInfo
