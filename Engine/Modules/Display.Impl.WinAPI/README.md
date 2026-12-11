# PonyEngine.Display.Impl.WinAPI modification module

Adds WinAPI implementation to [PonyEngine.Display.Impl](../Display.Impl).

Modifies `PonyEngine.Display.Impl` target.

## Dependencies

- [PonyEngine.Application](../Application)
- [PonyEngine.Display.Impl](../Display.Impl)
- [PonyEngine.Log](../Log)
- Windows SDK 10.0.26100.0

## CMake variables

These variables are used to configure the build of the module:

| Variable name                                   | Default value   | Description                                                                                                                                                                    |
|:------------------------------------------------|:---------------:|:-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `PONY_ENGINE_DISPLAY_ORDER`                     | p               | PonyEngine.Display.Impl module initialization order.                                                                                                                           |
| `PONY_ENGINE_DISPLAY_DEFAULT_WINDOW_ICON`       | "\"MAIN_ICON\"" | PonyEngine.Display.Impl default window icon. Must be a name of an icon resource in .rc file of the application. May be empty - in this case, it will use a default icon.       |
| `PONY_ENGINE_DISPLAY_DEFAULT_WINDOW_SMALL_ICON` | ""              | PonyEngine.Display.Impl default window small icon. Must be a name of an icon resource in .rc file of the application. May be empty - in this case, it will use a default icon. |
| `PONY_ENGINE_DISPLAY_DEFAULT_CURSOR_SHAPE`      | ""              | PonyEngine.Display.Impl default cursor shape. Must be a name of a cursor resource in .rc file of the application. May be empty - in this case, it will use a default cursor.   |

## For Pony Engine developers

- [DisplayService](Source/Display-DisplayService.cppm) - display service implementation;
- [DisplayServiceModule](Source/Display-DisplayServiceModule.cppm) - display service implementation module.
