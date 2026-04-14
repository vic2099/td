# White Label Implementation Guide

This guide provides step-by-step instructions for implementing white labeling in your TDLib-based application.

## Table of Contents

1. [Initial Setup](#initial-setup)
2. [Changing App Icons](#changing-app-icons)
3. [Customizing Colors and Themes](#customizing-colors-and-themes)
4. [Configuring Features](#configuring-features)
5. [Build Configuration](#build-configuration)
6. [Platform-Specific Implementation](#platform-specific-implementation)
7. [Testing and Validation](#testing-and-validation)

---

## 1. Initial Setup

### Step 1.1: Add Framework to Your Project

Copy the white label framework to your project:

```bash
cp -r example/whitelabel/src/BrandingConfig.* your-project/src/
```

### Step 1.2: Include in Your Build System

**CMake:**
```cmake
add_library(branding src/BrandingConfig.cpp src/BrandingConfig.h)
target_link_libraries(your_app PRIVATE branding)
```

**Makefile:**
```makefile
SOURCES += src/BrandingConfig.cpp
HEADERS += src/BrandingConfig.h
```

### Step 1.3: Initialize in Your Application

```cpp
#include "BrandingConfig.h"

int main() {
    // Initialize branding
    whitelabel::BrandingManager::getInstance().initialize("branding.json");
    
    // Your application code
    initApp();
    return 0;
}
```

---

## 2. Changing App Icons

### Step 2.1: Prepare Icon Assets

Create icons in the following sizes and formats:

**Android:**
- mdpi: 48x48px
- hdpi: 72x72px
- xhdpi: 96x96px
- xxhdpi: 144x144px
- xxxhdpi: 192x192px

**iOS:**
- 20x20, 29x29, 40x40, 58x58, 60x60, 76x76, 80x80, 87x87, 120x120, 152x152, 167x167, 180x180, 1024x1024

**Web:**
- 16x16, 32x32, 192x192, 512x512

### Step 2.2: Configure Icon Paths

Update your `branding.json`:

```json
{
  "app_icon": "assets/icons/app_icon.png",
  "app_icon_round": "assets/icons/app_icon_round.png",
  "notification_icon": "assets/icons/notification.png",
  "splash_screen": "assets/images/splash.png"
}
```

### Step 2.3: Platform-Specific Integration

**Android (AndroidManifest.xml):**
```xml
<application
    android:icon="@mipmap/ic_launcher"
    android:roundIcon="@mipmap/ic_launcher_round">
```

**iOS (Info.plist):**
```xml
<key>CFBundleIcons</key>
<dict>
    <key>CFBundlePrimaryIcon</key>
    <dict>
        <key>CFBundleIconFiles</key>
        <array>
            <string>AppIcon</string>
        </array>
    </dict>
</dict>
```

**Web (index.html):**
```html
<link rel="icon" type="image/png" href="assets/icons/favicon.png">
<link rel="apple-touch-icon" href="assets/icons/apple-touch-icon.png">
```

### Step 2.4: Load Icons at Runtime

```cpp
const auto& assets = config.getAssets();
std::string icon_path = assets.app_icon;

// Load icon using your platform's API
// Example for different platforms:
// - Android: BitmapFactory.decodeFile(icon_path)
// - iOS: UIImage(contentsOfFile: icon_path)
// - Qt: QIcon(icon_path.c_str())
```

---

## 3. Customizing Colors and Themes

### Step 3.1: Define Your Brand Colors

Choose colors that represent your brand:

```json
{
  "primary_color": "#007AFF",      // Main brand color
  "accent_color": "#FF2D55",       // Highlight/action color
  "background_color": "#FFFFFF",   // Main background
  "text_color": "#000000"          // Primary text
}
```

### Step 3.2: Implement Theme Provider

```cpp
class ThemeProvider {
 public:
    static ThemeProvider& getInstance() {
        static ThemeProvider instance;
        return instance;
    }
    
    void applyTheme(bool dark_mode) {
        auto& config = whitelabel::BrandingManager::getInstance().getConfig();
        const auto& theme = config.getTheme(dark_mode);
        
        // Apply to UI framework
        setPrimaryColor(theme.primary.toARGB());
        setAccentColor(theme.accent.toARGB());
        setBackgroundColor(theme.background.toARGB());
        setTextColor(theme.text_primary.toARGB());
    }
    
 private:
    void setPrimaryColor(uint32_t color);
    void setAccentColor(uint32_t color);
    void setBackgroundColor(uint32_t color);
    void setTextColor(uint32_t color);
};
```

### Step 3.3: Apply to TDLib

```cpp
void applyBrandingToTDLib(td::Client* client) {
    const auto& config = whitelabel::BrandingManager::getInstance().getConfig();
    const auto& theme = config.getLightTheme();
    
    // Set custom options that your UI layer will read
    client->send({1, td_api::make_object<td_api::setOption>(
        "app_primary_color",
        td_api::make_object<td_api::optionValueString>(theme.primary.toHex())
    )});
    
    client->send({1, td_api::make_object<td_api::setOption>(
        "app_accent_color",
        td_api::make_object<td_api::optionValueString>(theme.accent.toHex())
    )});
}
```

### Step 3.4: Platform-Specific Theme Application

**Android (styles.xml):**
```xml
<style name="AppTheme" parent="Theme.MaterialComponents.Light">
    <item name="colorPrimary">@color/branding_primary</item>
    <item name="colorAccent">@color/branding_accent</item>
    <item name="android:windowBackground">@color/branding_background</item>
</style>
```

**iOS (Swift):**
```swift
extension UIColor {
    static var brandPrimary: UIColor {
        let config = BrandingManager.shared.config
        let theme = config.lightTheme
        return UIColor(rgb: theme.primary.toRGBA())
    }
}
```

**Web (CSS):**
```css
:root {
    --primary-color: var(--branding-primary, #007AFF);
    --accent-color: var(--branding-accent, #FF2D55);
}

.button-primary {
    background-color: var(--primary-color);
}
```

---

## 4. Configuring Features

### Step 4.1: Define Feature Set

Decide which features your white label app should include:

```json
{
  "enable_calls": true,           // Voice/video calls
  "enable_secret_chats": true,    // End-to-end encrypted chats
  "enable_channels": true,        // Public channels
  "enable_groups": true,          // Group chats
  "enable_bots": false,           // Bot interactions
  "enable_stickers": true,        // Sticker packs
  "enable_gif_search": true,      // GIF search
  "enable_location_sharing": false // GPS location
}
```

### Step 4.2: Implement Feature Checks

```cpp
class FeatureManager {
 public:
    static bool isFeatureEnabled(const std::string& feature) {
        const auto& features = 
            whitelabel::BrandingManager::getInstance()
                .getConfig()
                .getFeatures();
        
        if (feature == "calls") return features.enable_calls;
        if (feature == "secret_chats") return features.enable_secret_chats;
        if (feature == "channels") return features.enable_channels;
        if (feature == "groups") return features.enable_groups;
        if (feature == "bots") return features.enable_bots;
        if (feature == "stickers") return features.enable_stickers;
        
        return false;
    }
};
```

### Step 4.3: Gate UI Elements

```cpp
void buildNavigationMenu() {
    addMenuItem("Chats", showChats);
    
    if (FeatureManager::isFeatureEnabled("calls")) {
        addMenuItem("Calls", showCalls);
    }
    
    if (FeatureManager::isFeatureEnabled("channels")) {
        addMenuItem("Channels", showChannels);
    }
    
    if (FeatureManager::isFeatureEnabled("bots")) {
        addMenuItem("Bots", showBots);
    }
}
```

### Step 4.4: Disable Backend Features

```cpp
void handleUserAction(const std::string& action) {
    if (action == "start_call") {
        if (!FeatureManager::isFeatureEnabled("calls")) {
            showError("Calls are not available in this version");
            return;
        }
        // Proceed with call
    }
}
```

---

## 5. Build Configuration

### Step 5.1: CMake Build Variants

```cmake
# Define build variants
set(BRANDING_VARIANT "default" CACHE STRING "Branding variant to build")

if(BRANDING_VARIANT STREQUAL "corporate")
    set(BRANDING_CONFIG "${CMAKE_SOURCE_DIR}/config/branding-corporate.json")
elseif(BRANDING_VARIANT STREQUAL "minimal")
    set(BRANDING_CONFIG "${CMAKE_SOURCE_DIR}/config/branding-minimal.json")
else()
    set(BRANDING_CONFIG "${CMAKE_SOURCE_DIR}/config/branding.json")
endif()

add_definitions(-DBRANDING_CONFIG_PATH="${BRANDING_CONFIG}")
```

Build different variants:
```bash
cmake -DBRANDING_VARIANT=corporate ..
cmake -DBRANDING_VARIANT=minimal ..
```

### Step 5.2: Gradle Product Flavors (Android)

```gradle
android {
    flavorDimensions "brand"
    
    productFlavors {
        brandA {
            dimension "brand"
            applicationId "com.branda.messenger"
            versionName "1.0.0"
            resValue "string", "app_name", "Brand A Messenger"
            buildConfigField "String", "BRANDING_CONFIG", 
                            "\"branding-a.json\""
        }
        
        brandB {
            dimension "brand"
            applicationId "com.brandb.chat"
            versionName "1.0.0"
            resValue "string", "app_name", "Brand B Chat"
            buildConfigField "String", "BRANDING_CONFIG", 
                            "\"branding-b.json\""
        }
    }
}
```

### Step 5.3: Xcode Build Configurations (iOS)

Create separate schemes for each brand:

1. Duplicate your scheme (⌘+D in scheme selector)
2. Rename to "App-BrandA", "App-BrandB", etc.
3. Set build settings:
   ```
   PRODUCT_BUNDLE_IDENTIFIER = com.branda.messenger
   PRODUCT_NAME = BrandA Messenger
   BRANDING_CONFIG_FILE = branding-a.json
   ```

---

## 6. Platform-Specific Implementation

### Android Implementation

**Step 1: Create Branding Helper**

```java
public class BrandingHelper {
    private static BrandingConfig config;
    
    public static void initialize(Context context) {
        try {
            InputStream is = context.getAssets().open("branding.json");
            String json = convertStreamToString(is);
            config = new Gson().fromJson(json, BrandingConfig.class);
        } catch (IOException e) {
            Log.e("Branding", "Failed to load config", e);
        }
    }
    
    public static BrandingConfig getConfig() {
        return config;
    }
    
    public static int getPrimaryColor() {
        return Color.parseColor(config.primaryColor);
    }
}
```

**Step 2: Apply in Application Class**

```java
public class MyApplication extends Application {
    @Override
    public void onCreate() {
        super.onCreate();
        BrandingHelper.initialize(this);
        applyBranding();
    }
    
    private void applyBranding() {
        BrandingConfig config = BrandingHelper.getConfig();
        
        // Set app theme
        setTheme(R.style.AppTheme);
        
        // Configure TDLib
        TdApi.SetOption option = new TdApi.SetOption(
            "app_primary_color",
            new TdApi.OptionValueString(config.primaryColor)
        );
        client.send(option, null);
    }
}
```

### iOS Implementation

**Step 1: Create BrandingManager.swift**

```swift
class BrandingManager {
    static let shared = BrandingManager()
    private(set) var config: BrandingConfig?
    
    func initialize() {
        guard let url = Bundle.main.url(forResource: "branding", 
                                       withExtension: "json"),
              let data = try? Data(contentsOf: url) else {
            print("Failed to load branding config")
            return
        }
        
        config = try? JSONDecoder().decode(BrandingConfig.self, from: data)
    }
    
    var primaryColor: UIColor {
        guard let hex = config?.primaryColor else {
            return .systemBlue
        }
        return UIColor(hexString: hex)
    }
}
```

**Step 2: Apply in AppDelegate**

```swift
@UIApplicationMain
class AppDelegate: UIResponder, UIApplicationDelegate {
    func application(_ application: UIApplication,
                    didFinishLaunchingWithOptions options: [UIApplication.LaunchOptionsKey: Any]?) -> Bool {
        
        BrandingManager.shared.initialize()
        applyBranding()
        return true
    }
    
    func applyBranding() {
        let config = BrandingManager.shared.config
        
        // Set navigation bar tint
        UINavigationBar.appearance().tintColor = 
            BrandingManager.shared.primaryColor
        
        // Configure TDLib
        let option = TdApi.SetOption(
            name: "app_primary_color",
            value: .string(config?.primaryColor ?? "#007AFF")
        )
        client.send(option)
    }
}
```

### Web Implementation

**Step 1: Load Configuration**

```javascript
class BrandingManager {
    static async initialize() {
        const response = await fetch('branding.json');
        this.config = await response.json();
        this.applyBranding();
    }
    
    static applyBranding() {
        // Set CSS variables
        document.documentElement.style.setProperty(
            '--primary-color', 
            this.config.primary_color
        );
        document.documentElement.style.setProperty(
            '--accent-color', 
            this.config.accent_color
        );
        
        // Set page title
        document.title = this.config.app_name;
        
        // Update favicon
        const favicon = document.querySelector('link[rel="icon"]');
        favicon.href = this.config.app_icon;
    }
}
```

**Step 2: Initialize on Load**

```javascript
// In your main.js or app initialization
window.addEventListener('DOMContentLoaded', async () => {
    await BrandingManager.initialize();
    initTDLib();
    renderApp();
});
```

---

## 7. Testing and Validation

### Step 7.1: Configuration Validation

```cpp
bool validateBranding() {
    const auto& config = whitelabel::BrandingManager::getInstance().getConfig();
    
    if (!config.validate()) {
        std::cerr << "Invalid branding configuration" << std::endl;
        return false;
    }
    
    // Check required assets exist
    const auto& assets = config.getAssets();
    if (!fileExists(assets.app_icon)) {
        std::cerr << "App icon not found: " << assets.app_icon << std::endl;
        return false;
    }
    
    return true;
}
```

### Step 7.2: Visual Testing Checklist

- [ ] App icon displays correctly on home screen
- [ ] Splash screen shows custom branding
- [ ] Primary color appears in navigation/toolbars
- [ ] Accent color used for buttons/links
- [ ] Light theme colors are correct
- [ ] Dark theme colors are correct
- [ ] All text is readable (good contrast)
- [ ] Custom logo appears in appropriate places

### Step 7.3: Feature Testing Checklist

- [ ] Disabled features don't appear in UI
- [ ] Disabled features are blocked in backend
- [ ] Enabled features work correctly
- [ ] Feature toggles can be changed without rebuild

### Step 7.4: Automated Testing

```cpp
TEST(BrandingTest, LoadConfiguration) {
    whitelabel::BrandingConfig config;
    ASSERT_TRUE(config.loadFromFile("test_branding.json"));
    EXPECT_EQ(config.getMetadata().app_name, "Test App");
}

TEST(BrandingTest, ColorParsing) {
    auto color = whitelabel::Color::fromHex("#FF0000");
    EXPECT_EQ(color.r, 255);
    EXPECT_EQ(color.g, 0);
    EXPECT_EQ(color.b, 0);
}

TEST(BrandingTest, FeatureFlags) {
    whitelabel::BrandingConfig config;
    config.loadFromFile("test_branding.json");
    EXPECT_TRUE(config.getFeatures().enable_calls);
}
```

---

## Best Practices Summary

1. **Keep branding configs in version control** - Track changes to different brand configurations
2. **Use build variants/flavors** - Separate builds for different brands
3. **Validate early** - Check configuration at app startup
4. **Graceful fallbacks** - Use default values if config is missing/invalid
5. **Test thoroughly** - Verify all branding elements on all platforms
6. **Document changes** - Keep changelog of branding updates
7. **Asset optimization** - Compress images, use appropriate formats
8. **Accessibility** - Ensure color contrast meets WCAG standards

---

## Troubleshooting

**Problem: Configuration not loading**
```cpp
// Add detailed logging
if (!config.loadFromFile(path)) {
    std::cerr << "Failed to load: " << path << std::endl;
    std::cerr << "Current directory: " << getCurrentDirectory() << std::endl;
    std::cerr << "File exists: " << fileExists(path) << std::endl;
}
```

**Problem: Colors not applying**
```cpp
// Verify color parsing
auto color = Color::fromHex("#007AFF");
std::cout << "Parsed color: R=" << (int)color.r 
          << " G=" << (int)color.g 
          << " B=" << (int)color.b << std::endl;
```

**Problem: Icons not showing**
```cpp
// Check asset paths
const auto& assets = config.getAssets();
std::cout << "Looking for icon: " << assets.app_icon << std::endl;
std::cout << "Absolute path: " << getAbsolutePath(assets.app_icon) << std::endl;
```

---

For more examples and detailed API documentation, see [README.md](README.md).
