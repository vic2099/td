# TDLib White Label Framework

A comprehensive white-labeling framework for TDLib-based messaging applications. This framework allows you to easily customize app icons, colors, themes, branding, and features to create custom-branded messaging apps.

## Table of Contents

- [Features](#features)
- [Quick Start](#quick-start)
- [Configuration](#configuration)
- [Integration Guide](#integration-guide)
- [Examples](#examples)
- [API Reference](#api-reference)
- [Platform-Specific Notes](#platform-specific-notes)

## Features

### 🎨 Theme Customization
- **Dual Theme Support**: Complete light and dark theme configurations
- **Color Customization**: Primary, accent, background, text, and message colors
- **Runtime Theme Switching**: Switch themes without restarting the app
- **RGB/Hex Color Support**: Easy color definition in multiple formats

### 🏷️ Branding
- **App Metadata**: Name, package ID, version, company info
- **Asset Management**: Icons, logos, splash screens
- **Platform Support**: Android, iOS, Web, Desktop
- **Multiple Icon Sizes**: Automatic handling of platform-specific icon requirements

### ⚡ Feature Flags
- **Granular Control**: Enable/disable specific features
- **Calls & Video**: Toggle voice and video calling
- **Secret Chats**: Control end-to-end encrypted chats
- **Channels & Groups**: Enable or disable community features
- **Bots & Stickers**: Control bot interactions and sticker support
- **Location Sharing**: Toggle GPS-based features

### 🔧 Configuration Options
- **JSON-Based Config**: Simple, readable configuration files
- **Runtime Updates**: Change settings without rebuilding
- **Custom Options**: Extend with your own configuration keys
- **Validation**: Built-in configuration validation

## Quick Start

### 1. Build the Example

```bash
cd example/whitelabel
mkdir build && cd build
cmake ..
make
```

### 2. Run with Default Branding

```bash
./whitelabel_example
```

### 3. Run with Custom Branding

```bash
./whitelabel_example ../config/branding-corporate.json
```

## Configuration

### Basic Configuration File

Create a `branding.json` file:

```json
{
  "app_name": "MyMessenger",
  "app_package": "com.mycompany.messenger",
  "app_version": "1.0.0",
  "company_name": "My Company Inc.",
  
  "primary_color": "#007AFF",
  "accent_color": "#FF2D55",
  
  "app_icon": "assets/icons/app_icon.png",
  "logo": "assets/images/logo.png",
  
  "enable_calls": true,
  "enable_channels": true,
  "enable_stickers": true
}
```

### Configuration Options

#### App Metadata
| Field | Type | Description | Required |
|-------|------|-------------|----------|
| `app_name` | string | Display name of the app | ✓ |
| `app_package` | string | Package/bundle identifier | ✓ |
| `app_version` | string | Version string (e.g., "1.0.0") | ✓ |
| `company_name` | string | Company or organization name | |
| `support_url` | string | Support website URL | |
| `privacy_url` | string | Privacy policy URL | |
| `terms_url` | string | Terms of service URL | |
| `website` | string | Main website | |
| `support_email` | string | Support email address | |
| `copyright_text` | string | Copyright notice | |

#### Theme Colors
| Field | Type | Description | Default |
|-------|------|-------------|---------|
| `primary_color` | hex | Primary brand color | #007AFF |
| `accent_color` | hex | Accent/highlight color | #FF2D55 |
| `background_color` | hex | Main background color | #FFFFFF |
| `text_color` | hex | Primary text color | #000000 |

#### Assets
| Field | Type | Description |
|-------|------|-------------|
| `app_icon` | path | Main app icon |
| `app_icon_round` | path | Round icon (Android) |
| `notification_icon` | path | Notification icon |
| `splash_screen` | path | Splash screen image |
| `logo` | path | App logo |
| `logo_dark` | path | Logo for dark theme |

#### Feature Flags
| Flag | Description | Default |
|------|-------------|---------|
| `enable_calls` | Enable voice/video calls | true |
| `enable_secret_chats` | Enable secret chats | true |
| `enable_channels` | Enable channels | true |
| `enable_groups` | Enable groups | true |
| `enable_bots` | Enable bot interactions | true |
| `enable_stickers` | Enable stickers | true |
| `enable_gif_search` | Enable GIF search | true |
| `enable_location_sharing` | Enable location sharing | true |
| `enable_notifications` | Enable notifications | true |

## Integration Guide

### Step 1: Include Headers

```cpp
#include "BrandingConfig.h"
#include <td/telegram/Client.h>
```

### Step 2: Initialize Branding

```cpp
using namespace whitelabel;

// Initialize branding manager with config file
BrandingManager::getInstance().initialize("config/branding.json");

// Get branding configuration
const auto& config = BrandingManager::getInstance().getConfig();
const auto& metadata = config.getMetadata();
```

### Step 3: Apply to TDLib

```cpp
// Get theme colors
const auto& theme = config.getLightTheme();

// Create TDLib client
auto client_manager = std::make_unique<td::ClientManager>();
auto client_id = client_manager->create_client_id();

// Set custom options
client_manager->send(client_id, 1, 
    td_api::make_object<td_api::setOption>(
        "app_primary_color",
        td_api::make_object<td_api::optionValueString>(theme.primary.toHex())
    )
);
```

### Step 4: Use in UI Layer

```cpp
// Get colors for UI elements
const auto& theme = config.getTheme(dark_mode_enabled);

uint32_t primary_color = theme.primary.toARGB();
uint32_t background_color = theme.background.toARGB();

// Apply to your UI framework
// (platform-specific implementation)
```

## Examples

### Example 1: Basic White Label App

See `src/whitelabel_example.cpp` for a complete example that demonstrates:
- Loading branding configuration
- Displaying branding information
- Applying theme colors to TDLib
- Runtime theme switching
- Custom option management

### Example 2: Corporate Messenger

Configuration for an enterprise messaging app with limited features:

```bash
./whitelabel_example config/branding-corporate.json
```

Features:
- Professional blue/gold color scheme
- Disabled stickers and GIFs
- Hidden phone numbers for privacy
- Corporate branding

### Example 3: Minimal Chat App

A simple, lightweight messenger:

```bash
./whitelabel_example config/branding-minimal.json
```

Features:
- Clean green/purple design
- Only essential features enabled
- Focused on direct messaging
- Minimal UI

## API Reference

### BrandingConfig Class

#### Methods

**Loading Configuration**
```cpp
bool loadFromFile(const std::string& file_path);
bool loadFromJSON(const std::string& json_string);
```

**Saving Configuration**
```cpp
bool saveToFile(const std::string& file_path) const;
std::string toJSON() const;
```

**Accessing Configuration**
```cpp
const AppMetadata& getMetadata() const;
const ThemeColors& getLightTheme() const;
const ThemeColors& getDarkTheme() const;
const ThemeColors& getTheme(bool dark_mode) const;
const BrandingAssets& getAssets() const;
const FeatureFlags& getFeatures() const;
```

**Custom Options**
```cpp
std::string getCustomOption(const std::string& key) const;
void setCustomOption(const std::string& key, const std::string& value);
```

**Validation**
```cpp
bool validate() const;
```

### Color Class

#### Methods

```cpp
static Color fromHex(const std::string& hex);
std::string toHex() const;
uint32_t toARGB() const;
uint32_t toRGBA() const;
```

#### Example

```cpp
Color blue = Color::fromHex("#007AFF");
std::cout << "Hex: " << blue.toHex() << std::endl;
uint32_t argb = blue.toARGB();
```

### BrandingManager (Singleton)

```cpp
// Get instance
BrandingManager& manager = BrandingManager::getInstance();

// Initialize
manager.initialize("config/branding.json");

// Access config
const BrandingConfig& config = manager.getConfig();

// Reload configuration
manager.reload();
```

## Platform-Specific Notes

### Android

**Icon Resources**

Place icons in the appropriate density folders:

```
android/
  app/src/main/res/
    mipmap-mdpi/ic_launcher.png (48x48)
    mipmap-hdpi/ic_launcher.png (72x72)
    mipmap-xhdpi/ic_launcher.png (96x96)
    mipmap-xxhdpi/ic_launcher.png (144x144)
    mipmap-xxxhdpi/ic_launcher.png (192x192)
```

**Color Resources**

Apply branding colors in `values/colors.xml`:

```xml
<resources>
    <color name="primary">@color/branding_primary</color>
    <color name="accent">@color/branding_accent</color>
</resources>
```

**Gradle Configuration**

Use product flavors for multiple brands:

```gradle
productFlavors {
    brand1 {
        applicationId "com.brand1.app"
        resValue "string", "app_name", "Brand1 Messenger"
    }
    brand2 {
        applicationId "com.brand2.app"
        resValue "string", "app_name", "Brand2 Chat"
    }
}
```

### iOS

**Icon Assets**

Add to `Assets.xcassets/AppIcon.appiconset/`:

```
Icon-20.png (20x20)
Icon-29.png (29x29)
Icon-40.png (40x40)
Icon-60.png (60x60)
Icon-76.png (76x76)
Icon-83.5.png (83.5x83.5)
Icon-1024.png (1024x1024)
```

**Info.plist**

Update app metadata:

```xml
<key>CFBundleDisplayName</key>
<string>${APP_NAME}</string>
<key>CFBundleIdentifier</key>
<string>${BUNDLE_ID}</string>
```

### Web

**Manifest**

Create `manifest.json`:

```json
{
  "name": "MyMessenger",
  "short_name": "MyMsg",
  "icons": [
    {
      "src": "icons/icon-192.png",
      "sizes": "192x192",
      "type": "image/png"
    },
    {
      "src": "icons/icon-512.png",
      "sizes": "512x512",
      "type": "image/png"
    }
  ],
  "theme_color": "#007AFF",
  "background_color": "#FFFFFF"
}
```

**CSS Variables**

Apply theme colors:

```css
:root {
  --primary-color: #007AFF;
  --accent-color: #FF2D55;
  --background-color: #FFFFFF;
}
```

## Build System Integration

### CMake Example

```cmake
# Set branding configuration at build time
set(BRANDING_CONFIG "${CMAKE_SOURCE_DIR}/config/branding.json")
add_definitions(-DBRANDING_CONFIG="${BRANDING_CONFIG}")

# Include white label framework
add_subdirectory(example/whitelabel)
link_libraries(whitelabel_framework)
```

### Preprocessor Defines

```cmake
# Define brand-specific colors at compile time
add_definitions(
  -DBRAND_PRIMARY_COLOR=0xFF007AFF
  -DBRAND_ACCENT_COLOR=0xFFFF2D55
)
```

## Advanced Usage

### Custom Server Configuration

```json
{
  "api_id": 12345,
  "api_hash": "your_api_hash_here",
  "api_endpoint": "https://api.yourdomain.com",
  "use_test_dc": false
}
```

### Runtime Theme Switching

```cpp
bool dark_mode = getUserPreference("dark_mode");
const auto& theme = config.getTheme(dark_mode);

// Apply theme colors
applyThemeToUI(theme);

// Update TDLib options
updateTDLibOptions(theme);
```

### Dynamic Branding Updates

```cpp
// Download new branding config from server
std::string new_config = downloadBrandingConfig();

// Apply new configuration
config.loadFromJSON(new_config);

// Save locally
config.saveToFile("config/branding.json");

// Reload UI with new branding
reloadUI();
```

## Best Practices

1. **Version Control**: Keep different branding configs in separate files
2. **Asset Organization**: Use consistent directory structure for assets
3. **Color Contrast**: Ensure sufficient contrast for accessibility
4. **Icon Quality**: Provide high-resolution icons for all platforms
5. **Feature Parity**: Test all enabled features thoroughly
6. **Configuration Validation**: Always validate config before deployment
7. **Backward Compatibility**: Handle missing config fields gracefully

## Troubleshooting

### Configuration Not Loading

```cpp
if (!config.loadFromFile("branding.json")) {
    std::cerr << "Failed to load branding config" << std::endl;
    // Use default configuration
}
```

### Invalid Colors

```cpp
if (!config.validate()) {
    std::cerr << "Invalid branding configuration" << std::endl;
    // Fall back to defaults
}
```

### Missing Assets

- Check file paths are relative to the correct working directory
- Verify assets exist at specified paths
- Use absolute paths if necessary

## License

This white label framework is provided as part of TDLib examples.
See the main TDLib LICENSE file for details.

## Support

For questions or issues:
- GitHub Issues: [Create an issue](https://github.com/tdlib/td/issues)
- TDLib Documentation: [tdlib.github.io](https://tdlib.github.io/)

## Contributing

Contributions are welcome! Please:
1. Follow the existing code style
2. Add tests for new features
3. Update documentation
4. Submit a pull request

---

**Happy White Labeling!** 🎨
