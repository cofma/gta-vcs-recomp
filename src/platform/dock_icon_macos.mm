// macOS: the game's Dock icon. The game is a bare program the launcher starts (not an app bundle), so the Dock showed
// the generic one; vcs.icns beside it (CMakeLists.txt: launcher/make_icon.py --game-icns, the game's scene by day) is
// set as the application's icon once SDL has made NSApp.
#import <AppKit/AppKit.h>

#include <cstdio>

namespace platform
{
    void setDockIconFromFile(const char *path)
    {
        @autoreleasepool
        {
            NSImage *image = [[NSImage alloc] initWithContentsOfFile:[NSString stringWithUTF8String:path]];
            if (!image)
            {
                std::fprintf(stderr, "[platform] no Dock icon: %s not read\n", path);
                return;
            }
            [NSApp setApplicationIconImage:image];
        }
    }
}
