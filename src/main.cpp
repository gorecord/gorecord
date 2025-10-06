/**
 * Discord Hybrid Client - Point d'entrée principal
 * 
 * Combine les meilleures fonctionnalités de LibreDiscord et Abbadon
 * pour créer un client Discord moderne et performant.
 * 
 * Architecture hybride :
 * - Core (LibreDiscord) : Protocole Discord, WebSocket, RTP
 * - Audio (Hybride) : Moteur audio optimisé avec DSP
 * - UI (Abbadon) : Interface moderne et personnalisable
 * - Integration : Orchestration des composants
 */

#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <chrono>
#include <csignal>

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#endif

#include "integration/hybrid_client.hpp"
#include "platform/platform.hpp"
#include "core/config.hpp"

using namespace std;

// Configuration globale
namespace {
    const string APP_NAME = "GoRecord";
    const string APP_VERSION = "1.0.0";
    const string APP_AUTHOR = "GoRecord Community";
}

/**
 * Point d'entrée principal de l'application
 */
int main(int argc, char* argv[]) {
    try {
        // Initialisation de la plateforme
        Platform::Initialize();
        
        cout << "=== " << APP_NAME << " v" << APP_VERSION << " ===" << endl;
        cout << "Initialisation du client hybride..." << endl;
        
        // Configuration
        Config::Config config;
        if (!config.Load()) {
            cerr << "Erreur : Impossible de charger la configuration" << endl;
            return 1;
        }
        
        // Création du client hybride
        auto client = make_unique<HybridClient>(config);
        
        if (!client->Initialize()) {
            cerr << "Erreur : Impossible d'initialiser le client" << endl;
            return 1;
        }
        
        cout << "Client initialisé avec succès !" << endl;
        cout << "Démarrage de l'interface utilisateur..." << endl;
        
        // Lancement de l'interface utilisateur
        int result = client->Run();
        
        cout << "Arrêt du client..." << endl;
        client->Shutdown();
        
        return result;
        
    } catch (const exception& e) {
        cerr << "Erreur fatale : " << e.what() << endl;
        return 1;
    } catch (...) {
        cerr << "Erreur fatale inconnue" << endl;
        return 1;
    }
}

/**
 * Gestionnaire de signaux pour arrêt propre
 */
void SignalHandler(int signal) {
    cout << "\nSignal reçu (" << signal << "), arrêt du client..." << endl;
    exit(0);
}

/**
 * Configuration des signaux
 */
void SetupSignalHandlers() {
    signal(SIGINT, SignalHandler);
    signal(SIGTERM, SignalHandler);
    
#ifdef _WIN32
    signal(SIGBREAK, SignalHandler);
#endif
}
