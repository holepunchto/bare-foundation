import { tag, handle, from, Handle } from 'bare-foundation-registry'

/** A request to load a URL, as an `NSURLRequest`. */
interface FoundationURLRequest {
  readonly URL: URL | null

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class FoundationURLRequest {
  static [from](handle: Handle): FoundationURLRequest

  /** Throws a `TypeError`. Use `requestWithURL()`. */
  protected constructor()

  /** `requestWithURL:`. Throws for a string that is not a URL, as `new URL()` does. */
  static requestWithURL(URL: URL | string): FoundationURLRequest
}

export = FoundationURLRequest
