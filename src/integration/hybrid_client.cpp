/**
 * Implémentation du client hybride
 */

#include "hybrid_client.hpp"
#include <iostream>
#include <signal.h>

// Forward declarations pour éviter les erreurs de compilation
namespace Core {
    class DiscordClient {
    public:
        DiscordClient(const Config::Config& config) {
            std::cout << "DiscordClient créé" << std::endl;
        }
        ~DiscordClient() = default;
        bool Initialize() { 
            std::cout << "DiscordClient initialisé" << std::endl;
            return true; 
        }
        void Shutdown() {
            std::cout << "DiscordClient arrêté" << std::endl;
        }
    };
}

namespace Audio {
    class AudioManager {
    public:
        AudioManager(const Config::Config& config) {
            std::cout << "AudioManager créé" << std::endl;
        }
        ~AudioManager() = default;
        bool Initialize() { 
            std::cout << "AudioManager initialisé" << std::endl;
            return true; 
        }
        void Shutdown() {
            std::cout << "AudioManager arrêté" << std::endl;
        }
    };
}

namespace UI {
    class MainWindow {
    public:
        MainWindow(const Config::Config& config) {
            std::cout << "MainWindow créé" << std::endl;
        }
        ~MainWindow() = default;
        bool Initialize() { 
            std::cout << "MainWindow initialisé" << std::endl;
            return true; 
        }
        void Shutdown() {
            std::cout << "MainWindow arrêté" << std::endl;
        }
        int Run() {
            std::cout << "MainWindow en cours d'exécution..." << std::endl;
            std::cout << "Appuyez sur Entrée pour quitter..." << std::endl;
            std::cin.get();
            return 0;
        }
    };
}

HybridClient::HybridClient(const Config::Config& config)
    : config_(config), initialized_(false), running_(false) {
    std::cout << "HybridClient créé" << std::endl;
}

HybridClient::~HybridClient() {
    Shutdown();
}

bool HybridClient::Initialize() {
    std::cout << "Initialisation du client hybride..." << std::endl;
    
    if (!InitializeCore()) {
        std::cerr << "Erreur : Impossible d'initialiser le core" << std::endl;
        return false;
    }
    
    if (!InitializeAudio()) {
        std::cerr << "Erreur : Impossible d'initialiser l'audio" << std::endl;
        return false;
    }
    
    if (!InitializeUI()) {
        std::cerr << "Erreur : Impossible d'initialiser l'UI" << std::endl;
        return false;
    }
    
    initialized_ = true;
    std::cout << "Client hybride initialisé avec succès !" << std::endl;
    return true;
}

void HybridClient::Shutdown() {
    if (!initialized_) return;
    
    std::cout << "Arrêt du client hybride..." << std::endl;
    
    if (main_window_) {
        main_window_->Shutdown();
        main_window_.reset();
    }
    
    if (audio_manager_) {
        audio_manager_->Shutdown();
        audio_manager_.reset();
    }
    
    if (discord_client_) {
        discord_client_->Shutdown();
        discord_client_.reset();
    }
    
    initialized_ = false;
    std::cout << "Client hybride arrêté" << std::endl;
}

int HybridClient::Run() {
    if (!initialized_) {
        std::cerr << "Erreur : Client non initialisé" << std::endl;
        return 1;
    }
    
    running_ = true;
    std::cout << "Démarrage de la boucle principale..." << std::endl;
    
    // Boucle principale simplifiée
    int result = main_window_->Run();
    
    running_ = false;
    return result;
}

bool HybridClient::InitializeCore() {
    std::cout << "Initialisation du module core..." << std::endl;
    
    try {
        discord_client_ = std::make_unique<Core::DiscordClient>(config_);
        return discord_client_->Initialize();
    } catch (const std::exception& e) {
        std::cerr << "Erreur core : " << e.what() << std::endl;
        return false;
    }
}

bool HybridClient::InitializeAudio() {
    std::cout << "Initialisation du module audio..." << std::endl;
    
    try {
        audio_manager_ = std::make_unique<Audio::AudioManager>(config_);
        return audio_manager_->Initialize();
    } catch (const std::exception& e) {
        std::cerr << "Erreur audio : " << e.what() << std::endl;
        return false;
    }
}

bool HybridClient::InitializeUI() {
    std::cout << "Initialisation du module UI..." << std::endl;
    
    try {
        main_window_ = std::make_unique<UI::MainWindow>(config_);
        return main_window_->Initialize();
    } catch (const std::exception& e) {
        std::cerr << "Erreur UI : " << e.what() << std::endl;
        return false;
    }
}
