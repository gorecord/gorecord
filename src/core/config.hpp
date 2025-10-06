/**
 * Configuration du client hybride
 * 
 * Gère tous les paramètres de l'application :
 * - Configuration Discord (token, API)
 * - Paramètres audio (backend, qualité)
 * - Interface utilisateur (thème, préférences)
 * - Intégration des composants
 */

#pragma once

#include <string>
#include <map>
#include <memory>
#include <fstream>
#include <iostream>

namespace Config {

/**
 * Structure de configuration audio
 */
struct AudioConfig {
    std::string backend = "wasapi";           // Backend audio préféré
    int buffer_size = 128;                    // Taille du buffer (samples)
    int sample_rate = 48000;                  // Fréquence d'échantillonnage
    int bitrate = 128;                        // Bitrate audio (kbps)
    bool noise_gate = true;                   // Noise gate activé
    bool compression = true;                  // Compression dynamique
    double input_gain = 1.0;                  // Gain d'entrée
    double output_gain = 1.0;                 // Gain de sortie
    bool monitoring = false;                   // Monitoring de la voix
    std::string input_device = "";            // Périphérique d'entrée
    std::string output_device = "";           // Périphérique de sortie
};

/**
 * Structure de configuration Discord
 */
struct DiscordConfig {
    std::string token = "";                   // Token Discord
    std::string api_base = "https://discord.com/api/v9";
    std::string gateway_url = "";             // URL du gateway (auto-détectée)
    bool memory_db = false;                    // Base de données en mémoire
    bool autoconnect = false;                 // Connexion automatique
    std::string user_agent = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36";
    int concurrent_requests = 20;             // Requêtes simultanées
};

/**
 * Structure de configuration UI
 */
struct UIConfig {
    std::string theme = "dark";               // Thème (dark/light)
    std::string css_file = "main.css";       // Fichier CSS principal
    bool animations = true;                   // Animations activées
    bool custom_emojis = true;               // Emojis personnalisés
    bool stock_emojis = true;                // Emojis système
    double font_scale = 1.0;                 // Échelle de police
    bool save_state = true;                  // Sauvegarde de l'état
    bool hide_to_tray = false;               // Masquer dans la barre système
    bool alt_menu = false;                    // Menu avec Alt
    std::string language = "fr";             // Langue de l'interface
};

/**
 * Structure de configuration notifications
 */
struct NotificationConfig {
    bool enabled = true;                      // Notifications activées
    bool play_sound = true;                   // Sons de notification
    bool show_preview = true;                 // Aperçu des messages
    bool mention_sound = true;                // Son pour les mentions
};

/**
 * Configuration principale du client
 */
class Config {
public:
    Config();
    ~Config() = default;
    
    // Chargement et sauvegarde
    bool Load();
    bool Save();
    bool LoadFromFile(const std::string& filename);
    bool SaveToFile(const std::string& filename);
    
    // Getters
    const AudioConfig& GetAudio() const { return audio_; }
    const DiscordConfig& GetDiscord() const { return discord_; }
    const UIConfig& GetUI() const { return ui_; }
    const NotificationConfig& GetNotifications() const { return notifications_; }
    
    // Setters
    void SetAudio(const AudioConfig& config) { audio_ = config; }
    void SetDiscord(const DiscordConfig& config) { discord_ = config; }
    void SetUI(const UIConfig& config) { ui_ = config; }
    void SetNotifications(const NotificationConfig& config) { notifications_ = config; }
    
    // Configuration spécifique
    void SetDiscordToken(const std::string& token);
    void SetAudioBackend(const std::string& backend);
    void SetTheme(const std::string& theme);
    
    // Validation
    bool Validate();
    std::string GetLastError() const { return last_error_; }
    
    // Chemins
    std::string GetConfigPath() const;
    std::string GetResourcePath() const;
    std::string GetCachePath() const;
    std::string GetLogPath() const;
    
private:
    AudioConfig audio_;
    DiscordConfig discord_;
    UIConfig ui_;
    NotificationConfig notifications_;
    
    std::string last_error_;
    std::string config_file_;
    
    // Méthodes internes
    void SetDefaults();
    bool CreateDirectories();
    std::string GetDefaultConfigPath() const;
    bool ParseConfigFile(const std::string& content);
    std::string SerializeConfig() const;
};

} // namespace Config
