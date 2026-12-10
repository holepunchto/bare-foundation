const binding = require('../binding')
const registry = require('bare-foundation-registry')
const wrap = require('./wrap')
const { WRAP, wrapObject } = wrap

module.exports = exports = class FoundationURLRequest {
  constructor(...args) {
    const tag = args[0] === WRAP ? args[1] : null

    this._tag = tag === null ? this._init(...args) : tag

    this._token = binding.claim(this._tag, this)
  }

  get [registry.tag]() {
    return this._tag
  }

  get [registry.handle]() {
    return binding.handle(this._tag)
  }

  static [registry.from](handle) {
    return wrapObject(binding.adopt(handle))
  }

  _init() {
    throw new TypeError('URLRequest cannot be created, use requestWithURL')
  }

  // `requestWithURL:`.
  static requestWithURL(URL) {
    return wrap(FoundationURLRequest, binding.urlRequestRequestWithURL(fromURL(URL)))
  }

  get URL() {
    const url = binding.urlRequestURL(this._tag)

    return url === null ? null : new globalThis.URL(url)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: FoundationURLRequest },

      URL: this.URL
    }
  }
}

// An `NSURL` crosses as the string of a JavaScript `URL`, which checks it.
function fromURL(url) {
  if (typeof url !== 'string' && !(url instanceof globalThis.URL)) return url

  return new globalThis.URL(url).href
}
