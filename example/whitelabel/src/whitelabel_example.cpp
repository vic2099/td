//
// White Label TDLib Example Application
//
// This example demonstrates how to use the white label branding framework
// with TDLib to create a custom-branded messaging application.
//

#include "BrandingConfig.h"
#include <td/telegram/Client.h>
#include <td/telegram/td_api.h>
#include <td/telegram/td_api.hpp>

#include <iostream>
#include <memory>
#include <string>

namespace td_api = td::td_api;
using namespace whitelabel;

class WhiteLabelApp {
 public:
  WhiteLabelApp(const std::string& branding_config_path) {
    // Initialize branding configuration
    if (!BrandingManager::getInstance().initialize(branding_config_path)) {
      std::cerr << "Failed to load branding configuration from: " << branding_config_path << std::endl;
      std::cerr << "Using default branding configuration." << std::endl;
    }

    const auto& config = BrandingManager::getInstance().getConfig();
    const auto& metadata = config.getMetadata();

    std::cout << "==================================================" << std::endl;
    std::cout << "  " << metadata.app_name << " v" << metadata.app_version << std::endl;
    std::cout << "  " << metadata.company_name << std::endl;
    std::cout << "  " << metadata.copyright_text << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << std::endl;

    displayBrandingInfo();
    initializeTDLib();
  }

  void displayBrandingInfo() {
    const auto& config = BrandingManager::getInstance().getConfig();
    const auto& metadata = config.getMetadata();
    const auto& theme = config.getLightTheme();
    const auto& features = config.getFeatures();
    const auto& assets = config.getAssets();

    std::cout << "Branding Configuration:" << std::endl;
    std::cout << "  App Name: " << metadata.app_name << std::endl;
    std::cout << "  Package: " << metadata.app_package << std::endl;
    std::cout << "  Version: " << metadata.app_version << std::endl;
    std::cout << "  Support: " << metadata.support_url << std::endl;
    std::cout << std::endl;

    std::cout << "Theme Colors:" << std::endl;
    std::cout << "  Primary: " << theme.primary.toHex() << std::endl;
    std::cout << "  Accent: " << theme.accent.toHex() << std::endl;
    std::cout << "  Background: " << theme.background.toHex() << std::endl;
    std::cout << "  Text Primary: " << theme.text_primary.toHex() << std::endl;
    std::cout << std::endl;

    std::cout << "Feature Flags:" << std::endl;
    std::cout << "  Calls: " << (features.enable_calls ? "✓" : "✗") << std::endl;
    std::cout << "  Secret Chats: " << (features.enable_secret_chats ? "✓" : "✗") << std::endl;
    std::cout << "  Channels: " << (features.enable_channels ? "✓" : "✗") << std::endl;
    std::cout << "  Groups: " << (features.enable_groups ? "✓" : "✗") << std::endl;
    std::cout << "  Bots: " << (features.enable_bots ? "✓" : "✗") << std::endl;
    std::cout << "  Stickers: " << (features.enable_stickers ? "✓" : "✗") << std::endl;
    std::cout << "  GIF Search: " << (features.enable_gif_search ? "✓" : "✗") << std::endl;
    std::cout << "  Location Sharing: " << (features.enable_location_sharing ? "✓" : "✗") << std::endl;
    std::cout << "  Notifications: " << (features.enable_notifications ? "✓" : "✗") << std::endl;
    std::cout << std::endl;

    std::cout << "Assets:" << std::endl;
    std::cout << "  App Icon: " << assets.app_icon << std::endl;
    std::cout << "  Logo: " << assets.logo << std::endl;
    std::cout << "  Splash Screen: " << assets.splash_screen << std::endl;
    std::cout << std::endl;
  }

  void initializeTDLib() {
    std::cout << "Initializing TDLib..." << std::endl;

    // Set log verbosity
    td::ClientManager::execute(td_api::make_object<td_api::setLogVerbosityLevel>(1));

    // Create client manager
    client_manager_ = std::make_unique<td::ClientManager>();
    client_id_ = client_manager_->create_client_id();

    // Apply branding configuration to TDLib
    applyBrandingToTDLib();

    std::cout << "TDLib initialized with client ID: " << client_id_ << std::endl;
    std::cout << std::endl;
  }

  void applyBrandingToTDLib() {
    const auto& config = BrandingManager::getInstance().getConfig();
    const auto& metadata = config.getMetadata();
    const auto& theme = config.getLightTheme();
    const auto& server_config = config.getServerConfig();

    std::cout << "Applying branding to TDLib..." << std::endl;

    // Set custom application name
    send_query(td_api::make_object<td_api::setOption>(
        "application_name",
        td_api::make_object<td_api::optionValueString>(metadata.app_name)
    ));

    // Set custom colors as options (these would be read by your UI layer)
    send_query(td_api::make_object<td_api::setOption>(
        "app_primary_color",
        td_api::make_object<td_api::optionValueString>(theme.primary.toHex())
    ));

    send_query(td_api::make_object<td_api::setOption>(
        "app_accent_color",
        td_api::make_object<td_api::optionValueString>(theme.accent.toHex())
    ));

    send_query(td_api::make_object<td_api::setOption>(
        "app_background_color",
        td_api::make_object<td_api::optionValueString>(theme.background.toHex())
    ));

    // Configure API credentials if using custom server
    if (server_config.api_id != 0) {
      send_query(td_api::make_object<td_api::setTdlibParameters>(
          td_api::make_object<td_api::tdlibParameters>(
              false,                                    // use_test_dc
              "tdlib",                                  // database_directory
              "",                                       // files_directory
              "",                                       // database_encryption_key
              true,                                     // use_file_database
              true,                                     // use_chat_info_database
              true,                                     // use_message_database
              true,                                     // use_secret_chats
              server_config.api_id,                     // api_id
              server_config.api_hash,                   // api_hash
              "en",                                     // system_language_code
              "Desktop",                                // device_model
              "",                                       // system_version
              metadata.app_version,                     // application_version
              false,                                    // enable_storage_optimizer
              false                                     // ignore_file_names
          )
      ));
    }

    std::cout << "Branding applied to TDLib." << std::endl;
  }

  void send_query(td_api::object_ptr<td_api::Function> f) {
    static uint64_t query_id = 0;
    client_manager_->send(client_id_, ++query_id, std::move(f));
  }

  void demonstrateThemeSwitching() {
    const auto& config = BrandingManager::getInstance().getConfig();

    std::cout << "\nTheme Switching Demo:" << std::endl;
    std::cout << "=====================" << std::endl;

    // Show light theme
    std::cout << "\nLight Theme Colors:" << std::endl;
    const auto& light = config.getLightTheme();
    std::cout << "  Primary: " << light.primary.toHex() << std::endl;
    std::cout << "  Background: " << light.background.toHex() << std::endl;
    std::cout << "  Text: " << light.text_primary.toHex() << std::endl;

    // Show dark theme
    std::cout << "\nDark Theme Colors:" << std::endl;
    const auto& dark = config.getDarkTheme();
    std::cout << "  Primary: " << dark.primary.toHex() << std::endl;
    std::cout << "  Background: " << dark.background.toHex() << std::endl;
    std::cout << "  Text: " << dark.text_primary.toHex() << std::endl;

    // Demonstrate runtime theme switching
    std::cout << "\nApplying dark theme..." << std::endl;
    send_query(td_api::make_object<td_api::setOption>(
        "app_primary_color",
        td_api::make_object<td_api::optionValueString>(dark.primary.toHex())
    ));

    send_query(td_api::make_object<td_api::setOption>(
        "app_background_color",
        td_api::make_object<td_api::optionValueString>(dark.background.toHex())
    ));
  }

  void demonstrateRuntimeCustomization() {
    auto& config = BrandingManager::getInstance().getConfig();

    std::cout << "\nRuntime Customization Demo:" << std::endl;
    std::cout << "============================" << std::endl;

    // Set custom options at runtime
    config.setCustomOption("custom_welcome_message", "Welcome to our app!");
    config.setCustomOption("max_file_size", "100MB");
    config.setCustomOption("enable_beta_features", "true");

    std::cout << "Custom options set:" << std::endl;
    std::cout << "  Welcome message: " << config.getCustomOption("custom_welcome_message") << std::endl;
    std::cout << "  Max file size: " << config.getCustomOption("max_file_size") << std::endl;
    std::cout << "  Beta features: " << config.getCustomOption("enable_beta_features") << std::endl;

    // Save updated configuration
    std::cout << "\nSaving configuration..." << std::endl;
    if (config.saveToFile("config/branding-modified.json")) {
      std::cout << "Configuration saved to: config/branding-modified.json" << std::endl;
    }
  }

  void run() {
    std::cout << "\nWhite Label App Running" << std::endl;
    std::cout << "======================" << std::endl;
    std::cout << "\nCommands:" << std::endl;
    std::cout << "  [t] - Toggle theme (light/dark)" << std::endl;
    std::cout << "  [c] - Show custom options" << std::endl;
    std::cout << "  [i] - Show branding info" << std::endl;
    std::cout << "  [q] - Quit" << std::endl;
    std::cout << std::endl;

    bool dark_mode = false;

    while (true) {
      std::cout << "> ";
      std::string command;
      std::getline(std::cin, command);

      if (command == "q") {
        break;
      } else if (command == "t") {
        dark_mode = !dark_mode;
        const auto& config = BrandingManager::getInstance().getConfig();
        const auto& theme = config.getTheme(dark_mode);

        std::cout << "\nSwitched to " << (dark_mode ? "dark" : "light") << " theme:" << std::endl;
        std::cout << "  Primary: " << theme.primary.toHex() << std::endl;
        std::cout << "  Background: " << theme.background.toHex() << std::endl;
        std::cout << "  Text: " << theme.text_primary.toHex() << std::endl;

        // Apply to TDLib
        send_query(td_api::make_object<td_api::setOption>(
            "app_primary_color",
            td_api::make_object<td_api::optionValueString>(theme.primary.toHex())
        ));
      } else if (command == "c") {
        demonstrateRuntimeCustomization();
      } else if (command == "i") {
        displayBrandingInfo();
      } else {
        std::cout << "Unknown command. Type 'q' to quit." << std::endl;
      }
    }

    std::cout << "Shutting down..." << std::endl;
  }

 private:
  std::unique_ptr<td::ClientManager> client_manager_;
  std::int32_t client_id_;
};

// ============================================================================
// Main Function
// ============================================================================

int main(int argc, char* argv[]) {
  std::string config_file = "config/branding.json";

  // Allow specifying config file from command line
  if (argc > 1) {
    config_file = argv[1];
  }

  std::cout << "Starting White Label TDLib Application" << std::endl;
  std::cout << "Using branding config: " << config_file << std::endl;
  std::cout << std::endl;

  try {
    WhiteLabelApp app(config_file);

    // Demonstrate theme switching
    app.demonstrateThemeSwitching();

    // Demonstrate runtime customization
    app.demonstrateRuntimeCustomization();

    // Run the interactive app
    app.run();

  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
