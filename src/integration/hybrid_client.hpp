/**
 * Client hybride principal - Orchestration des composants
 */

#pragma once

#include "core/config.hpp"
#include <memory>
#include <string>

// Forward declarations
namespace Core {
    class DiscordClient;
}

namespace Audio {
    class AudioManager;
}

namespace UI {
    class MainWindow;
}

/**
 * Client hybride principal qui orchestre tous les composants
 */
class HybridClient {
public:
    explicit HybridClient(const Config::Config& config);
    ~HybridClient();
    
    // Initialisation et arrêt
    bool Initialize();
    void Shutdown();
    
    // Boucle principale
    int Run();
    
    // Gestion des composants
    bool InitializeCore();
    bool InitializeAudio();
    bool InitializeUI();
    
    // Configuration
    const Config::Config& GetConfig() const { return config_; }
    
private:
    Config::Config config_;
    
    // Composants principaux
    std::unique_ptr<Core::DiscordClient> discord_client_;
    std::unique_ptr<Audio::AudioManager> audio_manager_;
    std::unique_ptr<UI::MainWindow> main_window_;
    
    // État
    bool initialized_;
    bool running_;
    
    // Méthodes internes
    void SetupSignalHandlers();
    void Cleanup();
};
