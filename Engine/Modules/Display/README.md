# PonyEngine.Display feature module

Display API module. Provides interfaces for a display service.

The display service provides info about connected displays and allows to manage windows.

Adds `PonyEngine.Display` target as a static library.

## Dependencies

- [PonyEngine.Core](../Core)

## C\++ modules

### [PonyEngine.Display](Source/Display.cppm)

Provides display service interfaces.

It requires a platform specific modification module.
The modification module must add `:SurfaceHandle` sub-module
that contains `SurfaceHandle` type that represents a surface used by a render module on a given platform.

#### [IDisplayService](Source/Display-IDisplayService.cppm)

Main interface that has main display service functions.

#### [IDisplayObserver](Source/Display-IDisplayObserver.cppm)

Observer interface. Observers may be added to a display service and get callbacks on different events.

#### [WindowSupport](Source/Display-WindowSupport.cppm)

Window support. Describes what window features are available currently. You mustn't use unsupported features.

#### [CursorSupport](Source/Display-CursorSupport.cppm)

Cursor support. Describes what cursor features are available currently. You mustn't use unsupported features.
