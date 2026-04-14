//
// White Label Branding Configuration for TDLib Client Applications
// Copyright 2026
//
// This file provides a white-labeling framework for TDLib-based applications,
// allowing customization of app icons, colors, themes, and branding elements.
//

#pragma once

#include <string>
#include <cstdint>
#include <memory>
#include <map>
#include <vector>

namespace whitelabel {

// RGB color representation
struct Color {
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t a;  // Alpha channel

  Color() : r(0), g(0), b(0), a(255) {}
  Color(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255)
      : r(red), g(green), b(blue), a(alpha) {}

  // Create from hex string (e.g., "#FF0000" or "#FF0000FF")
  static Color fromHex(const std::string& hex);

  // Convert to hex string
  std::string toHex() const;

  // Convert to 32-bit ARGB integer
  uint32_t toARGB() const {
    return (static_cast<uint32_t>(a) << 24) |
           (static_cast<uint32_t>(r) << 16) |
           (static_cast<uint32_t>(g) << 8) |
           static_cast<uint32_t>(b);
  }

  // Convert to 32-bit RGBA integer
  uint32_t toRGBA() const {
    return (static_cast<uint32_t>(r) << 24) |
           (static_cast<uint32_t>(g) << 16) |
           (static_cast<uint32_t>(b) << 8) |
           static_cast<uint32_t>(a);
  }
};

// Theme configuration for light and dark modes
struct ThemeColors {
  Color primary;           // Primary brand color
  Color accent;            // Accent/highlight color
  Color background;        // Main background color
  Color surface;           // Surface/card background
  Color text_primary;      // Primary text color
  Color text_secondary;    // Secondary text color
  Color error;             // Error/warning color
  Color success;           // Success color

  // Message-specific colors
  Color message_out_bg;    // Outgoing message background
  Color message_in_bg;     // Incoming message background
  Color message_out_text;  // Outgoing message text
  Color message_in_text;   // Incoming message text

  ThemeColors() {
    // Default light theme colors
    primary = Color::fromHex("#007AFF");
    accent = Color::fromHex("#FF2D55");
    background = Color::fromHex("#FFFFFF");
    surface = Color::fromHex("#F2F2F7");
    text_primary = Color::fromHex("#000000");
    text_secondary = Color::fromHex("#8E8E93");
    error = Color::fromHex("#FF3B30");
    success = Color::fromHex("#34C759");
    message_out_bg = Color::fromHex("#007AFF");
    message_in_bg = Color::fromHex("#E5E5EA");
    message_out_text = Color::fromHex("#FFFFFF");
    message_in_text = Color::fromHex("#000000");
  }
};

// Asset paths for icons and images
struct BrandingAssets {
  std::string app_icon;              // Main app icon path
  std::string app_icon_round;        // Round app icon (Android)
  std::string notification_icon;     // Notification icon
  std::string splash_screen;         // Splash screen image
  std::string logo;                  // App logo
  std::string logo_dark;             // Logo for dark theme
  std::string default_avatar;        // Default user avatar
  std::string default_group_icon;    // Default group icon
  std::string default_channel_icon;  // Default channel icon

  // Platform-specific icon sizes
  std::map<std::string, std::string> android_icons;  // mipmap-* variants
  std::map<std::string, std::string> ios_icons;      // AppIcon sizes
};

// App metadata and branding information
struct AppMetadata {
  std::string app_name;              // Display name
  std::string app_package;           // Package/bundle identifier
  std::string app_version;           // Version string
  std::string company_name;          // Company/organization name
  std::string support_url;           // Support website URL
  std::string privacy_url;           // Privacy policy URL
  std::string terms_url;             // Terms of service URL
  std::string website;               // Main website
  std::string support_email;         // Support email
  std::string copyright_text;        // Copyright notice
};

// Feature flags for white label customization
struct FeatureFlags {
  bool enable_calls;                 // Enable voice/video calls
  bool enable_secret_chats;          // Enable secret chats
  bool enable_channels;              // Enable channels
  bool enable_groups;                // Enable groups
  bool enable_bots;                  // Enable bot interactions
  bool enable_stickers;              // Enable stickers
  bool enable_gif_search;            // Enable GIF search
  bool enable_location_sharing;      // Enable location sharing
  bool enable_contacts_sync;         // Enable contacts synchronization
  bool enable_notifications;         // Enable push notifications
  bool enable_background_updates;    // Enable background sync
  bool show_phone_number;            // Show user phone numbers
  bool custom_server;                // Use custom server endpoints

  FeatureFlags() {
    // Default: all features enabled
    enable_calls = true;
    enable_secret_chats = true;
    enable_channels = true;
    enable_groups = true;
    enable_bots = true;
    enable_stickers = true;
    enable_gif_search = true;
    enable_location_sharing = true;
    enable_contacts_sync = true;
    enable_notifications = true;
    enable_background_updates = true;
    show_phone_number = true;
    custom_server = false;
  }
};

// Server configuration for custom backends
struct ServerConfig {
  std::string api_endpoint;          // API server URL
  std::string file_endpoint;         // File server URL
  std::string cdn_endpoint;          // CDN server URL
  int32_t api_id;                    // Telegram API ID
  std::string api_hash;              // Telegram API hash
  bool use_test_dc;                  // Use test datacenter

  ServerConfig() {
    api_endpoint = "";
    file_endpoint = "";
    cdn_endpoint = "";
    api_id = 0;
    api_hash = "";
    use_test_dc = false;
  }
};

// Main branding configuration class
class BrandingConfig {
 public:
  BrandingConfig();
  ~BrandingConfig() = default;

  // Load configuration from JSON file
  bool loadFromFile(const std::string& file_path);

  // Load configuration from JSON string
  bool loadFromJSON(const std::string& json_string);

  // Save configuration to JSON file
  bool saveToFile(const std::string& file_path) const;

  // Get configuration as JSON string
  std::string toJSON() const;

  // Accessors
  const AppMetadata& getMetadata() const { return metadata_; }
  const ThemeColors& getLightTheme() const { return light_theme_; }
  const ThemeColors& getDarkTheme() const { return dark_theme_; }
  const BrandingAssets& getAssets() const { return assets_; }
  const FeatureFlags& getFeatures() const { return features_; }
  const ServerConfig& getServerConfig() const { return server_config_; }

  // Mutators
  void setMetadata(const AppMetadata& metadata) { metadata_ = metadata; }
  void setLightTheme(const ThemeColors& theme) { light_theme_ = theme; }
  void setDarkTheme(const ThemeColors& theme) { dark_theme_ = theme; }
  void setAssets(const BrandingAssets& assets) { assets_ = assets; }
  void setFeatures(const FeatureFlags& features) { features_ = features; }
  void setServerConfig(const ServerConfig& config) { server_config_ = config; }

  // Get theme based on dark mode setting
  const ThemeColors& getTheme(bool dark_mode) const {
    return dark_mode ? dark_theme_ : light_theme_;
  }

  // Validation
  bool validate() const;

  // Apply branding to TDLib options
  void applyToTDLibOptions(void* td_client) const;

  // Get custom option value (for runtime configuration)
  std::string getCustomOption(const std::string& key) const;
  void setCustomOption(const std::string& key, const std::string& value);

 private:
  AppMetadata metadata_;
  ThemeColors light_theme_;
  ThemeColors dark_theme_;
  BrandingAssets assets_;
  FeatureFlags features_;
  ServerConfig server_config_;
  std::map<std::string, std::string> custom_options_;

  // Helper methods for JSON parsing
  bool parseJSON(const std::string& json_string);
  std::string serializeJSON() const;
};

// Singleton accessor for global branding configuration
class BrandingManager {
 public:
  static BrandingManager& getInstance() {
    static BrandingManager instance;
    return instance;
  }

  // Initialize with configuration file
  bool initialize(const std::string& config_file_path);

  // Get current branding configuration
  const BrandingConfig& getConfig() const { return config_; }
  BrandingConfig& getConfig() { return config_; }

  // Reload configuration
  bool reload();

 private:
  BrandingManager() = default;
  ~BrandingManager() = default;
  BrandingManager(const BrandingManager&) = delete;
  BrandingManager& operator=(const BrandingManager&) = delete;

  BrandingConfig config_;
  std::string config_file_path_;
};

}  // namespace whitelabel
