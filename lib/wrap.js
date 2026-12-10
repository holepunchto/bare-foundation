const binding = require('../binding')

// Passed to a constructor in place of the arguments of its initializer, so
// that it wraps an object that already exists.
const WRAP = Symbol('bare.foundation.wrap')

module.exports = exports = function wrap(Class, tag) {
  if (tag === null) return null

  return binding.wrapper(tag) || new Class(WRAP, tag)
}

exports.WRAP = WRAP

// Wraps an object whose class is not known up front as the most specific class
// the module binds, so that its wrapper is never one of a less specific class.
exports.wrapObject = function wrapObject(tag) {
  if (tag === null) return null

  const wrapper = binding.wrapper(tag)

  if (wrapper) return wrapper

  const classes = {
    NSMutableAttributedString: require('./mutable-attributed-string'),
    NSAttributedString: require('./attributed-string'),
    NSNotificationCenter: require('./notification-center'),
    NSNotification: require('./notification'),
    NSOperationQueue: require('./operation-queue'),
    NSProcessInfo: require('./process-info'),
    NSRunLoop: require('./run-loop'),
    NSURLRequest: require('./url-request'),
    NSUndoManager: require('./undo-manager'),
    NSValue: require('./value'),
    NSObject: require('./object')
  }

  return new classes[binding.objectWrappedClass(tag)](WRAP, tag)
}
