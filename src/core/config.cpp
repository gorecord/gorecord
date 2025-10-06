/**
 * Implémentation de la configuration du client hybride
 */

#include "config.hpp"
#include "platform/platform.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>

namespace Config {

Config::Config() {
    SetDefaults();
    config_file_ = GetDefaultConfigPath();
}

bool Config::Load() {
    return LoadFromFile(config_file_);
}

bool Config::Save() {
    return SaveToFile(config_file_);
}

bool Config::LoadFromFile(const std::string& filename) {
    try {
        std::cout << "Tentative de chargement du fichier : " << filename << std::endl;
        std::ifstream file(filename);
        if (!file.is_open()) {
            last_error_ = "Impossible d'ouvrir le fichier de configuration : " + filename;
            std::cout << "Erreur : " << last_error_ << std::endl;
            return false;
        }
        
        std::stringstream buffer;
        buffer << file.rdbuf();
        file.close();
        
        return ParseConfigFile(buffer.str());
        
    } catch (const std::exception& e) {
        last_error_ = "Erreur lors du chargement : " + std::string(e.what());
        return false;
    }
}

bool Config::SaveToFile(const std::string& filename) {
    try {
        // Créer les répertoires si nécessaire
        std::filesystem::path path(filename);
        std::filesystem::create_directories(path.parent_path());
        
        std::ofstream file(filename);
        if (!file.is_open()) {
            last_error_ = "Impossible de créer le fichier de configuration : " + filename;
            return false;
        }
        
        file << SerializeConfig();
        file.close();
        
        return true;
        
    } catch (const std::exception& e) {
        last_error_ = "Erreur lors de la sauvegarde : " + std::string(e.what());
        return false;
    }
}

void Config::SetDefaults() {
    // Configuration audio par défaut
    audio_.backend = "wasapi";
    audio_.buffer_size = 128;
    audio_.sample_rate = 48000;
    audio_.bitrate = 128;
    audio_.noise_gate = true;
    audio_.compression = true;
    audio_.input_gain = 1.0;
    audio_.output_gain = 1.0;
    audio_.monitoring = false;
    
    // Configuration Discord par défaut
    discord_.api_base = "https://discord.com/api/v9";
    discord_.memory_db = false;
    discord_.autoconnect = false;
    discord_.user_agent = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36";
    discord_.concurrent_requests = 20;
    
    // Configuration UI par défaut
    ui_.theme = "dark";
    ui_.css_file = "main.css";
    ui_.animations = true;
    ui_.custom_emojis = true;
    ui_.stock_emojis = true;
    ui_.font_scale = 1.0;
    ui_.save_state = true;
    ui_.hide_to_tray = false;
    ui_.alt_menu = false;
    ui_.language = "fr";
    
    // Configuration notifications par défaut
    notifications_.enabled = true;
    notifications_.play_sound = true;
    notifications_.show_preview = true;
    notifications_.mention_sound = true;
}

bool Config::CreateDirectories() {
    try {
        std::filesystem::create_directories(GetConfigPath());
        std::filesystem::create_directories(GetCachePath());
        std::filesystem::create_directories(GetLogPath());
        return true;
    } catch (const std::exception& e) {
        last_error_ = "Erreur lors de la création des répertoires : " + std::string(e.what());
        return false;
    }
}

std::string Config::GetDefaultConfigPath() const {
    return Platform::GetConfigPath() + "/gorecord.ini";
}

std::string Config::GetConfigPath() const {
    return Platform::GetConfigPath();
}

std::string Config::GetResourcePath() const {
    return Platform::GetResourcePath();
}

std::string Config::GetCachePath() const {
    return Platform::GetCachePath();
}

std::string Config::GetLogPath() const {
    return Platform::GetLogPath();
}

void Config::SetDiscordToken(const std::string& token) {
    discord_.token = token;
}

void Config::SetAudioBackend(const std::string& backend) {
    audio_.backend = backend;
}

void Config::SetTheme(const std::string& theme) {
    ui_.theme = theme;
}

bool Config::Validate() {
    // Validation du token Discord
    if (discord_.token.empty()) {
        last_error_ = "Token Discord requis";
        return false;
    }
    
    // Validation de la configuration audio
    if (audio_.buffer_size < 64 || audio_.buffer_size > 4096) {
        last_error_ = "Taille de buffer audio invalide";
        return false;
    }
    
    if (audio_.sample_rate != 48000) {
        last_error_ = "Fréquence d'échantillonnage non supportée (48kHz requis)";
        return false;
    }
    
    if (audio_.bitrate < 64 || audio_.bitrate > 128) {
        last_error_ = "Bitrate audio invalide (64-128 kbps)";
        return false;
    }
    
    return true;
}

bool Config::ParseConfigFile(const std::string& content) {
    // Parseur simple pour fichier INI
    std::istringstream stream(content);
    std::string line;
    std::string current_section;
    
    while (std::getline(stream, line)) {
        // Ignorer les commentaires et lignes vides
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }
        
        // Section
        if (line[0] == '[' && line.back() == ']') {
            current_section = line.substr(1, line.length() - 2);
            continue;
        }
        
        // Clé = Valeur
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            
            // Supprimer les espaces
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);
            
            // Appliquer la configuration selon la section
            if (current_section == "audio") {
                if (key == "backend") audio_.backend = value;
                else if (key == "buffer_size") audio_.buffer_size = std::stoi(value);
                else if (key == "sample_rate") audio_.sample_rate = std::stoi(value);
                else if (key == "bitrate") audio_.bitrate = std::stoi(value);
                else if (key == "noise_gate") audio_.noise_gate = (value == "true");
                else if (key == "compression") audio_.compression = (value == "true");
                else if (key == "input_gain") audio_.input_gain = std::stod(value);
                else if (key == "output_gain") audio_.output_gain = std::stod(value);
                else if (key == "monitoring") audio_.monitoring = (value == "true");
                else if (key == "input_device") audio_.input_device = value;
                else if (key == "output_device") audio_.output_device = value;
            }
            else if (current_section == "discord") {
                if (key == "token") discord_.token = value;
                else if (key == "api_base") discord_.api_base = value;
                else if (key == "gateway_url") discord_.gateway_url = value;
                else if (key == "memory_db") discord_.memory_db = (value == "true");
                else if (key == "autoconnect") discord_.autoconnect = (value == "true");
                else if (key == "user_agent") discord_.user_agent = value;
                else if (key == "concurrent_requests") discord_.concurrent_requests = std::stoi(value);
            }
            else if (current_section == "ui") {
                if (key == "theme") ui_.theme = value;
                else if (key == "css_file") ui_.css_file = value;
                else if (key == "animations") ui_.animations = (value == "true");
                else if (key == "custom_emojis") ui_.custom_emojis = (value == "true");
                else if (key == "stock_emojis") ui_.stock_emojis = (value == "true");
                else if (key == "font_scale") ui_.font_scale = std::stod(value);
                else if (key == "save_state") ui_.save_state = (value == "true");
                else if (key == "hide_to_tray") ui_.hide_to_tray = (value == "true");
                else if (key == "alt_menu") ui_.alt_menu = (value == "true");
                else if (key == "language") ui_.language = value;
            }
            else if (current_section == "notifications") {
                if (key == "enabled") notifications_.enabled = (value == "true");
                else if (key == "play_sound") notifications_.play_sound = (value == "true");
                else if (key == "show_preview") notifications_.show_preview = (value == "true");
                else if (key == "mention_sound") notifications_.mention_sound = (value == "true");
            }
        }
    }
    
    return true;
}

std::string Config::SerializeConfig() const {
    std::ostringstream oss;
    
    oss << "# Configuration Discord Hybrid Client\n";
    oss << "# Généré automatiquement - Ne pas modifier manuellement\n\n";
    
    // Section audio
    oss << "[audio]\n";
    oss << "backend = " << audio_.backend << "\n";
    oss << "buffer_size = " << audio_.buffer_size << "\n";
    oss << "sample_rate = " << audio_.sample_rate << "\n";
    oss << "bitrate = " << audio_.bitrate << "\n";
    oss << "noise_gate = " << (audio_.noise_gate ? "true" : "false") << "\n";
    oss << "compression = " << (audio_.compression ? "true" : "false") << "\n";
    oss << "input_gain = " << audio_.input_gain << "\n";
    oss << "output_gain = " << audio_.output_gain << "\n";
    oss << "monitoring = " << (audio_.monitoring ? "true" : "false") << "\n";
    oss << "input_device = " << audio_.input_device << "\n";
    oss << "output_device = " << audio_.output_device << "\n\n";
    
    // Section Discord
    oss << "[discord]\n";
    oss << "token = " << (discord_.token.empty() ? "" : "***HIDDEN***") << "\n";
    oss << "api_base = " << discord_.api_base << "\n";
    oss << "gateway_url = " << discord_.gateway_url << "\n";
    oss << "memory_db = " << (discord_.memory_db ? "true" : "false") << "\n";
    oss << "autoconnect = " << (discord_.autoconnect ? "true" : "false") << "\n";
    oss << "user_agent = " << discord_.user_agent << "\n";
    oss << "concurrent_requests = " << discord_.concurrent_requests << "\n\n";
    
    // Section UI
    oss << "[ui]\n";
    oss << "theme = " << ui_.theme << "\n";
    oss << "css_file = " << ui_.css_file << "\n";
    oss << "animations = " << (ui_.animations ? "true" : "false") << "\n";
    oss << "custom_emojis = " << (ui_.custom_emojis ? "true" : "false") << "\n";
    oss << "stock_emojis = " << (ui_.stock_emojis ? "true" : "false") << "\n";
    oss << "font_scale = " << ui_.font_scale << "\n";
    oss << "save_state = " << (ui_.save_state ? "true" : "false") << "\n";
    oss << "hide_to_tray = " << (ui_.hide_to_tray ? "true" : "false") << "\n";
    oss << "alt_menu = " << (ui_.alt_menu ? "true" : "false") << "\n";
    oss << "language = " << ui_.language << "\n\n";
    
    // Section notifications
    oss << "[notifications]\n";
    oss << "enabled = " << (notifications_.enabled ? "true" : "false") << "\n";
    oss << "play_sound = " << (notifications_.play_sound ? "true" : "false") << "\n";
    oss << "show_preview = " << (notifications_.show_preview ? "true" : "false") << "\n";
    oss << "mention_sound = " << (notifications_.mention_sound ? "true" : "false") << "\n";
    
    return oss.str();
}

} // namespace Config
