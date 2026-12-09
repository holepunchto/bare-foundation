const binding = require('../binding')

// `NSRectEdge`, which Foundation only has on macOS.
if (binding.RECT_EDGE_MIN_X !== undefined) {
  exports.RectEdge = {
    MinX: binding.RECT_EDGE_MIN_X,
    MinY: binding.RECT_EDGE_MIN_Y,
    MaxX: binding.RECT_EDGE_MAX_X,
    MaxY: binding.RECT_EDGE_MAX_Y
  }
}
