# White Label Quick Start Guide

Get your custom-branded TDLib messaging app up and running in minutes!

## 🚀 Quick Start (5 Minutes)

### 1. Copy the Framework to Your Project

```bash
# Copy white label framework files
cp -r example/whitelabel/src/BrandingConfig.* your-app/src/

# Copy example configurations
cp -r example/whitelabel/config your-app/
```

### 2. Create Your Branding Configuration

Edit `config/branding.json`:

```json
{
  "app_name": "YourAppName",
  "app_package": "com.yourcompany.yourapp",
  "primary_color": "#YOUR_COLOR",
  "accent_color": "#YOUR_ACCENT",
  "app_icon": "path/to/your/icon.png"
}
```

### 3. Initialize in Your Code

```cpp
#include "BrandingConfig.h"

int main() {
    // Initialize branding
    whitelabel::BrandingManager::getInstance().initialize("config/branding.json");
    
    // Get configuration
    const auto& config = whitelabel::BrandingManager::getInstance().getConfig();
    const auto& metadata = config.getMetadata();
    
    std::cout << "Welcome to " << metadata.app_name << std::endl;
    
    // Your app code here...
}
```

### 4. Apply Colors to Your UI

```cpp
// Get theme colors
const auto& theme = config.getLightTheme();

// Use in your UI
uint32_t primaryColor = theme.primary.toARGB();
uint32_t accentColor = theme.accent.toARGB();
```

That's it! Your app is now white-labeled. 🎉

---

## 📋 Customization Checklist

### Essential Branding
- [ ] Set app name (`app_name`)
- [ ] Set package ID (`app_package`)
- [ ] Choose primary color (`primary_color`)
- [ ] Choose accent color (`accent_color`)
- [ ] Add app icon (`app_icon`)

### Optional Branding
- [ ] Add company name (`company_name`)
- [ ] Set support URL (`support_url`)
- [ ] Add splash screen (`splash_screen`)
- [ ] Customize logo (`logo`, `logo_dark`)
- [ ] Configure dark theme colors

### Feature Configuration
- [ ] Enable/disable calls (`enable_calls`)
- [ ] Enable/disable channels (`enable_channels`)
- [ ] Enable/disable stickers (`enable_stickers`)
- [ ] Enable/disable bots (`enable_bots`)

---

## 🎨 Common Customization Tasks

### Change App Name & Icon

```json
{
  "app_name": "MyMessenger",
  "app_icon": "assets/icons/my_icon.png",
  "notification_icon": "assets/icons/notification.png"
}
```

### Change Color Scheme

```json
{
  "primary_color": "#1E3A8A",
  "accent_color": "#F59E0B",
  "background_color": "#F9FAFB"
}
```

### Disable Features

```json
{
  "enable_bots": false,
  "enable_stickers": false,
  "enable_gif_search": false
}
```

### Add Support Links

```json
{
  "support_url": "https://yoursite.com/support",
  "privacy_url": "https://yoursite.com/privacy",
  "terms_url": "https://yoursite.com/terms"
}
```

---

## 🔧 Build & Run

### Build the Example

```bash
cd example/whitelabel
mkdir build && cd build
cmake ..
make
```

### Run with Default Config

```bash
./whitelabel_example
```

### Run with Custom Config

```bash
./whitelabel_example ../config/branding-corporate.json
```

### Run with Your Own Config

```bash
./whitelabel_example /path/to/your/branding.json
```

---

## 🎯 Platform-Specific Quick Start

### Android

1. **Add to your app/build.gradle:**
```gradle
productFlavors {
    myBrand {
        applicationId "com.mybrand.app"
        resValue "string", "app_name", "MyBrand"
    }
}
```

2. **Place icons in:**
```
app/src/main/res/
  mipmap-mdpi/ic_launcher.png
  mipmap-hdpi/ic_launcher.png
  mipmap-xhdpi/ic_launcher.png
  mipmap-xxhdpi/ic_launcher.png
  mipmap-xxxhdpi/ic_launcher.png
```

3. **Load branding:**
```java
BrandingHelper.initialize(context);
int primaryColor = BrandingHelper.getPrimaryColor();
```

### iOS

1. **Add branding.json to Xcode project**

2. **Initialize in AppDelegate:**
```swift
BrandingManager.shared.initialize()
let primaryColor = BrandingManager.shared.primaryColor
```

3. **Update Info.plist:**
```xml
<key>CFBundleDisplayName</key>
<string>MyBrand</string>
```

### Web

1. **Load configuration:**
```javascript
await BrandingManager.initialize();
```

2. **Apply to CSS:**
```javascript
document.documentElement.style.setProperty(
    '--primary-color', 
    BrandingManager.config.primary_color
);
```

---

## 🎨 Color Picker Guide

### Recommended Color Combinations

**Professional Blue:**
- Primary: `#1E3A8A` (Dark Blue)
- Accent: `#3B82F6` (Bright Blue)

**Modern Green:**
- Primary: `#10B981` (Emerald)
- Accent: `#34D399` (Light Green)

**Corporate Purple:**
- Primary: `#7C3AED` (Purple)
- Accent: `#A78BFA` (Light Purple)

**Energetic Orange:**
- Primary: `#F59E0B` (Amber)
- Accent: `#FBBF24` (Yellow)

**Classic Red:**
- Primary: `#EF4444` (Red)
- Accent: `#F87171` (Light Red)

### Color Testing Tools

- [Contrast Checker](https://webaim.org/resources/contrastchecker/) - Ensure accessibility
- [Coolors](https://coolors.co/) - Generate color palettes
- [Adobe Color](https://color.adobe.com/) - Create color schemes

---

## 📱 Icon Sizes Reference

### Android Icon Sizes
| Density | Size (px) | Folder |
|---------|-----------|--------|
| mdpi | 48 × 48 | mipmap-mdpi |
| hdpi | 72 × 72 | mipmap-hdpi |
| xhdpi | 96 × 96 | mipmap-xhdpi |
| xxhdpi | 144 × 144 | mipmap-xxhdpi |
| xxxhdpi | 192 × 192 | mipmap-xxxhdpi |

### iOS Icon Sizes
| Purpose | Size (px) | Required |
|---------|-----------|----------|
| iPhone App | 60 × 60 @ 2x, 3x | ✓ |
| iPad App | 76 × 76 @ 1x, 2x | ✓ |
| App Store | 1024 × 1024 | ✓ |
| Spotlight | 40 × 40 @ 2x, 3x | |
| Settings | 29 × 29 @ 2x, 3x | |

### Web Icon Sizes
| Type | Size (px) | Format |
|------|-----------|--------|
| Favicon | 16 × 16, 32 × 32 | ICO/PNG |
| Apple Touch Icon | 180 × 180 | PNG |
| Android Chrome | 192 × 192, 512 × 512 | PNG |

---

## ✅ Testing Your White Label App

### Visual Checklist
```bash
# Run the example to see your branding
./whitelabel_example config/branding.json

# Check what will be displayed:
# - App name
# - Version
# - Company name
# - Colors (primary, accent, background)
# - Enabled features
# - Asset paths
```

### Validation
```cpp
// Validate your configuration
if (!config.validate()) {
    std::cerr << "Configuration is invalid!" << std::endl;
}
```

### Quick Test Commands
```bash
# Test with different configs
./whitelabel_example config/branding.json
./whitelabel_example config/branding-corporate.json
./whitelabel_example config/branding-minimal.json

# Test theme switching
# (use 't' command in interactive mode)
```

---

## 🆘 Common Issues & Solutions

### Issue: Config file not found
**Solution:**
```cpp
// Use absolute path or check working directory
std::cout << "Current dir: " << std::filesystem::current_path() << std::endl;
```

### Issue: Colors not showing
**Solution:**
```cpp
// Verify color parsing
auto color = Color::fromHex("#007AFF");
std::cout << "R:" << (int)color.r << " G:" << (int)color.g << " B:" << (int)color.b << std::endl;
```

### Issue: Icons not loading
**Solution:**
- Check file paths are relative to working directory
- Verify files exist at specified locations
- Use absolute paths if needed

### Issue: Features not disabling
**Solution:**
```cpp
// Check feature flags
const auto& features = config.getFeatures();
std::cout << "Calls enabled: " << features.enable_calls << std::endl;
```

---

## 📚 Next Steps

1. **Read Full Documentation:** [README.md](README.md)
2. **Implementation Guide:** [IMPLEMENTATION_GUIDE.md](IMPLEMENTATION_GUIDE.md)
3. **Explore Example Code:** `src/whitelabel_example.cpp`
4. **Try Different Configs:** Test all example configurations
5. **Customize Your Brand:** Create your own branding.json

---

## 💡 Pro Tips

1. **Keep it Simple:** Start with basic branding (name, colors, icon) then add more
2. **Test Early:** Validate configuration before building
3. **Version Control:** Keep different brand configs in separate files
4. **Use Build Variants:** Create separate builds for each brand
5. **Document Changes:** Note why features are enabled/disabled

---

## 🎓 Learning Path

### Beginner
1. Change app name and colors ✓
2. Add custom icon ✓
3. Test with example app ✓

### Intermediate
1. Configure feature flags ✓
2. Create multiple brand variants ✓
3. Implement theme switching ✓

### Advanced
1. Add custom options ✓
2. Integrate with TDLib ✓
3. Build platform-specific versions ✓

---

**Ready to create your white label app? Let's go!** 🚀

For questions or issues, see [README.md](README.md) or [IMPLEMENTATION_GUIDE.md](IMPLEMENTATION_GUIDE.md).
