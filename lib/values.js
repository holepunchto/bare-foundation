const registry = require('bare-foundation-registry')
const { adopt } = require('./handle')

// The kinds of value that native code tells apart, as `bridging.h` reads them.
const VALUE = 0
const OBJECT = 1
const URL_KIND = 2
const ARRAY = 3
const DICTIONARY = 4

// A value crosses as its kind and a payload. A wrapper from any addon crosses
// as its object, a `URL` as an `NSURL`, an array as an `NSArray` and a plain
// object as an `NSDictionary`.
exports.toValue = toValue

// A dictionary crosses as `[key, kind, payload]` entries.
exports.toDictionary = toDictionary

exports.toNullableDictionary = function toNullableDictionary(value, name) {
  return value === null ? null : toDictionary(value, name)
}

function toValue(value, name) {
  if (
    value === null ||
    typeof value === 'string' ||
    typeof value === 'number' ||
    typeof value === 'boolean'
  ) {
    return [VALUE, value]
  }

  if (typeof value === 'object') {
    if (value instanceof URL) return [URL_KIND, value.href]

    if (Array.isArray(value)) return [ARRAY, value.map((element) => toValue(element, name))]

    if (registry.handle in value) return [OBJECT, adopt(value)]

    if (isPlainObject(value)) return [DICTIONARY, toDictionary(value, name)]
  }

  throw new TypeError(
    `Expected a string, number, boolean, null, URL, array, plain object or wrapper for '${name}'`
  )
}

function toDictionary(object, name) {
  if (typeof object !== 'object' || object === null || !isPlainObject(object)) {
    throw new TypeError(`Expected a plain object for '${name}'`)
  }

  return Object.entries(object).map(([key, value]) => [key, ...toValue(value, key)])
}

function isPlainObject(value) {
  const prototype = Object.getPrototypeOf(value)

  return prototype === Object.prototype || prototype === null
}
