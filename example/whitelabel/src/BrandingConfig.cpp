//
// White Label Branding Configuration Implementation
//

#include "BrandingConfig.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cstring>

namespace whitelabel {

// ============================================================================
// Color Implementation
// ============================================================================

Color Color::fromHex(const std::string& hex) {
  std::string hex_str = hex;

  // Remove '#' prefix if present
  if (!hex_str.empty() && hex_str[0] == '#') {
    hex_str = hex_str.substr(1);
  }

  // Parse hex string
  uint32_t value = 0;
  std::istringstream iss(hex_str);
  iss >> std::hex >> value;

  Color color;
  if (hex_str.length() == 6) {
    // RGB format
    color.r = (value >> 16) & 0xFF;
    color.g = (value >> 8) & 0xFF;
    color.b = value & 0xFF;
    color.a = 255;
  } else if (hex_str.length() == 8) {
    // RGBA format
    color.r = (value >> 24) & 0xFF;
    color.g = (value >> 16) & 0xFF;
    color.b = (value >> 8) & 0xFF;
    color.a = value & 0xFF;
  }

  return color;
}

std::string Color::toHex() const {
  std::ostringstream oss;
  oss << "#"
      << std::hex << std::setfill('0')
      << std::setw(2) << static_cast<int>(r)
      << std::setw(2) << static_cast<int>(g)
      << std::setw(2) << static_cast<int>(b);

  if (a != 255) {
    oss << std::setw(2) << static_cast<int>(a);
  }

  return oss.str();
}

// ============================================================================
// BrandingConfig Implementation
// ============================================================================

BrandingConfig::BrandingConfig() {
  // Initialize with default values
  metadata_.app_name = "TDLib App";
  metadata_.app_package = "com.example.tdlibapp";
  metadata_.app_version = "1.0.0";
  metadata_.company_name = "Your Company";
  metadata_.support_url = "https://example.com/support";
  metadata_.privacy_url = "https://example.com/privacy";
  metadata_.terms_url = "https://example.com/terms";
  metadata_.website = "https://example.com";
  metadata_.support_email = "support@example.com";
  metadata_.copyright_text = "Copyright © 2026 Your Company";

  // Light and dark themes use defaults from constructors
  light_theme_ = ThemeColors();

  // Dark theme colors
  dark_theme_ = ThemeColors();
  dark_theme_.primary = Color::fromHex("#0A84FF");
  dark_theme_.accent = Color::fromHex("#FF375F");
  dark_theme_.background = Color::fromHex("#000000");
  dark_theme_.surface = Color::fromHex("#1C1C1E");
  dark_theme_.text_primary = Color::fromHex("#FFFFFF");
  dark_theme_.text_secondary = Color::fromHex("#8E8E93");
  dark_theme_.error = Color::fromHex("#FF453A");
  dark_theme_.success = Color::fromHex("#32D74B");
  dark_theme_.message_out_bg = Color::fromHex("#0A84FF");
  dark_theme_.message_in_bg = Color::fromHex("#2C2C2E");
  dark_theme_.message_out_text = Color::fromHex("#FFFFFF");
  dark_theme_.message_in_text = Color::fromHex("#FFFFFF");

  // Default feature flags
  features_ = FeatureFlags();
}

bool BrandingConfig::loadFromFile(const std::string& file_path) {
  std::ifstream file(file_path);
  if (!file.is_open()) {
    return false;
  }

  std::stringstream buffer;
  buffer << file.rdbuf();
  return loadFromJSON(buffer.str());
}

bool BrandingConfig::loadFromJSON(const std::string& json_string) {
  // This is a simplified JSON parser for demonstration
  // In production, use a proper JSON library like nlohmann/json or RapidJSON
  return parseJSON(json_string);
}

bool BrandingConfig::saveToFile(const std::string& file_path) const {
  std::ofstream file(file_path);
  if (!file.is_open()) {
    return false;
  }

  file << toJSON();
  return true;
}

std::string BrandingConfig::toJSON() const {
  return serializeJSON();
}

bool BrandingConfig::validate() const {
  // Validate required fields
  if (metadata_.app_name.empty()) {
    return false;
  }
  if (metadata_.app_package.empty()) {
    return false;
  }

  // Validate server config if custom server is enabled
  if (features_.custom_server) {
    if (server_config_.api_id == 0 || server_config_.api_hash.empty()) {
      return false;
    }
  }

  return true;
}

void BrandingConfig::applyToTDLibOptions(void* td_client) const {
  // This method would integrate with TDLib's setOption API
  // Example integration (requires TDLib Client header):

  // Set app-specific options
  // client->send({ 1, make_object<setOption>("app_name",
  //                make_object<optionValueString>(metadata_.app_name)) });

  // Set theme colors as custom options
  // client->send({ 1, make_object<setOption>("app_primary_color",
  //                make_object<optionValueString>(light_theme_.primary.toHex())) });

  // For this example, we'll just demonstrate the concept
  // In a real implementation, you would call TDLib's setOption for each config value
}

std::string BrandingConfig::getCustomOption(const std::string& key) const {
  auto it = custom_options_.find(key);
  if (it != custom_options_.end()) {
    return it->second;
  }
  return "";
}

void BrandingConfig::setCustomOption(const std::string& key, const std::string& value) {
  custom_options_[key] = value;
}

// ============================================================================
// JSON Parsing (Simplified Implementation)
// ============================================================================

// Helper function to extract JSON string value
static std::string extractJSONString(const std::string& json, const std::string& key) {
  std::string search_key = "\"" + key + "\"";
  size_t pos = json.find(search_key);
  if (pos == std::string::npos) {
    return "";
  }

  pos = json.find(":", pos);
  if (pos == std::string::npos) {
    return "";
  }

  pos = json.find("\"", pos);
  if (pos == std::string::npos) {
    return "";
  }

  size_t start = pos + 1;
  size_t end = json.find("\"", start);
  if (end == std::string::npos) {
    return "";
  }

  return json.substr(start, end - start);
}

// Helper function to extract JSON boolean value
static bool extractJSONBool(const std::string& json, const std::string& key, bool default_value = false) {
  std::string search_key = "\"" + key + "\"";
  size_t pos = json.find(search_key);
  if (pos == std::string::npos) {
    return default_value;
  }

  pos = json.find(":", pos);
  if (pos == std::string::npos) {
    return default_value;
  }

  // Skip whitespace
  while (pos < json.length() && (json[pos] == ':' || json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\n')) {
    pos++;
  }

  if (json.substr(pos, 4) == "true") {
    return true;
  }
  return false;
}

// Helper function to extract JSON integer value
static int32_t extractJSONInt(const std::string& json, const std::string& key, int32_t default_value = 0) {
  std::string search_key = "\"" + key + "\"";
  size_t pos = json.find(search_key);
  if (pos == std::string::npos) {
    return default_value;
  }

  pos = json.find(":", pos);
  if (pos == std::string::npos) {
    return default_value;
  }

  std::string value_str;
  pos++;
  while (pos < json.length() && (json[pos] == ' ' || json[pos] == '\t')) {
    pos++;
  }

  while (pos < json.length() && (std::isdigit(json[pos]) || json[pos] == '-')) {
    value_str += json[pos];
    pos++;
  }

  if (value_str.empty()) {
    return default_value;
  }

  return std::stoi(value_str);
}

bool BrandingConfig::parseJSON(const std::string& json_string) {
  // Simplified JSON parsing - in production use a proper JSON library

  // Parse metadata
  metadata_.app_name = extractJSONString(json_string, "app_name");
  metadata_.app_package = extractJSONString(json_string, "app_package");
  metadata_.app_version = extractJSONString(json_string, "app_version");
  metadata_.company_name = extractJSONString(json_string, "company_name");
  metadata_.support_url = extractJSONString(json_string, "support_url");
  metadata_.privacy_url = extractJSONString(json_string, "privacy_url");
  metadata_.terms_url = extractJSONString(json_string, "terms_url");
  metadata_.website = extractJSONString(json_string, "website");
  metadata_.support_email = extractJSONString(json_string, "support_email");
  metadata_.copyright_text = extractJSONString(json_string, "copyright_text");

  // Parse theme colors
  std::string primary_color = extractJSONString(json_string, "primary_color");
  if (!primary_color.empty()) {
    light_theme_.primary = Color::fromHex(primary_color);
  }

  std::string accent_color = extractJSONString(json_string, "accent_color");
  if (!accent_color.empty()) {
    light_theme_.accent = Color::fromHex(accent_color);
  }

  // Parse assets
  assets_.app_icon = extractJSONString(json_string, "app_icon");
  assets_.notification_icon = extractJSONString(json_string, "notification_icon");
  assets_.splash_screen = extractJSONString(json_string, "splash_screen");
  assets_.logo = extractJSONString(json_string, "logo");

  // Parse feature flags
  features_.enable_calls = extractJSONBool(json_string, "enable_calls", true);
  features_.enable_secret_chats = extractJSONBool(json_string, "enable_secret_chats", true);
  features_.enable_channels = extractJSONBool(json_string, "enable_channels", true);
  features_.enable_groups = extractJSONBool(json_string, "enable_groups", true);
  features_.enable_bots = extractJSONBool(json_string, "enable_bots", true);
  features_.enable_stickers = extractJSONBool(json_string, "enable_stickers", true);
  features_.enable_notifications = extractJSONBool(json_string, "enable_notifications", true);

  // Parse server config
  server_config_.api_id = extractJSONInt(json_string, "api_id", 0);
  server_config_.api_hash = extractJSONString(json_string, "api_hash");
  server_config_.use_test_dc = extractJSONBool(json_string, "use_test_dc", false);

  return true;
}

std::string BrandingConfig::serializeJSON() const {
  std::ostringstream json;

  json << "{\n";
  json << "  \"app_name\": \"" << metadata_.app_name << "\",\n";
  json << "  \"app_package\": \"" << metadata_.app_package << "\",\n";
  json << "  \"app_version\": \"" << metadata_.app_version << "\",\n";
  json << "  \"company_name\": \"" << metadata_.company_name << "\",\n";
  json << "  \"support_url\": \"" << metadata_.support_url << "\",\n";
  json << "  \"privacy_url\": \"" << metadata_.privacy_url << "\",\n";
  json << "  \"terms_url\": \"" << metadata_.terms_url << "\",\n";
  json << "  \"website\": \"" << metadata_.website << "\",\n";
  json << "  \"support_email\": \"" << metadata_.support_email << "\",\n";
  json << "  \"copyright_text\": \"" << metadata_.copyright_text << "\",\n";
  json << "  \"primary_color\": \"" << light_theme_.primary.toHex() << "\",\n";
  json << "  \"accent_color\": \"" << light_theme_.accent.toHex() << "\",\n";
  json << "  \"app_icon\": \"" << assets_.app_icon << "\",\n";
  json << "  \"notification_icon\": \"" << assets_.notification_icon << "\",\n";
  json << "  \"splash_screen\": \"" << assets_.splash_screen << "\",\n";
  json << "  \"logo\": \"" << assets_.logo << "\",\n";
  json << "  \"enable_calls\": " << (features_.enable_calls ? "true" : "false") << ",\n";
  json << "  \"enable_secret_chats\": " << (features_.enable_secret_chats ? "true" : "false") << ",\n";
  json << "  \"enable_channels\": " << (features_.enable_channels ? "true" : "false") << ",\n";
  json << "  \"enable_groups\": " << (features_.enable_groups ? "true" : "false") << ",\n";
  json << "  \"enable_bots\": " << (features_.enable_bots ? "true" : "false") << ",\n";
  json << "  \"enable_stickers\": " << (features_.enable_stickers ? "true" : "false") << ",\n";
  json << "  \"enable_notifications\": " << (features_.enable_notifications ? "true" : "false") << ",\n";
  json << "  \"api_id\": " << server_config_.api_id << ",\n";
  json << "  \"api_hash\": \"" << server_config_.api_hash << "\",\n";
  json << "  \"use_test_dc\": " << (server_config_.use_test_dc ? "true" : "false") << "\n";
  json << "}\n";

  return json.str();
}

// ============================================================================
// BrandingManager Implementation
// ============================================================================

bool BrandingManager::initialize(const std::string& config_file_path) {
  config_file_path_ = config_file_path;
  return config_.loadFromFile(config_file_path);
}

bool BrandingManager::reload() {
  if (config_file_path_.empty()) {
    return false;
  }
  return config_.loadFromFile(config_file_path_);
}

}  // namespace whitelabel
