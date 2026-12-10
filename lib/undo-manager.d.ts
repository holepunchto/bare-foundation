import { tag, handle, from, Handle } from 'bare-foundation-registry'

/** An undo manager, as an `NSUndoManager`. */
interface FoundationUndoManager {
  readonly canUndo: boolean

  readonly canRedo: boolean

  readonly undoing: boolean

  readonly redoing: boolean

  readonly undoRegistrationEnabled: boolean

  groupsByEvent: boolean

  levelsOfUndo: number

  readonly undoActionName: string | null

  readonly redoActionName: string | null

  readonly undoMenuItemTitle: string | null

  readonly redoMenuItemTitle: string | null

  readonly groupingLevel: number

  undo(): this

  redo(): this

  undoNestedGroup(): this

  beginUndoGrouping(): this

  endUndoGrouping(): this

  removeAllActions(): this

  disableUndoRegistration(): this

  enableUndoRegistration(): this

  setActionName(name: string): this

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class FoundationUndoManager {
  static [from](handle: Handle): FoundationUndoManager

  constructor()
}

export = FoundationUndoManager
