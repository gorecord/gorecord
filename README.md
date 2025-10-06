# GoRecord

Un client Discord moderne et performant qui combine les meilleures fonctionnalités de LibreDiscord et Abbadon.

**GoRecord** - Le client Discord "Loud & Clear" pour Windows.

## 🎯 Fonctionnalités

- **Audio haute qualité** : Moteur audio optimisé avec support multi-backend (WASAPI, DirectSound, ASIO, JACK, PulseAudio, ALSA)
- **Interface moderne** : UI fluide et personnalisable avec thèmes sombres/clair
- **Compatibilité Discord** : Support complet des API Discord (messages, voix, serveurs)
- **Performance** : Optimisé pour Windows avec build .exe autonome
- **Audio Loud & Clear** : Compression dynamique, noise gate, et traitement audio avancé

## 🚀 Installation

### Prérequis
- Windows 10/11
- Aucune dépendance système requise (tout inclus dans l'exécutable)

### Installation rapide
1. Téléchargez `gorecord.exe` depuis les releases
2. Double-cliquez pour lancer
3. Configurez votre token Discord dans les paramètres
4. Profitez !

## ⚙️ Configuration

### Token Discord
1. Ouvrez Discord dans votre navigateur
2. Appuyez sur F12 pour ouvrir les outils de développement
3. Allez dans l'onglet "Application" > "Local Storage" > "https://discord.com"
4. Copiez la valeur de "token"
5. Collez-la dans les paramètres du client

### Configuration audio
- **Backend** : Choisissez WASAPI pour la meilleure qualité sur Windows
- **Buffer size** : 64-128 samples pour une latence minimale
- **Bitrate** : 64-128 kbps pour un équilibre qualité/bande passante
- **Noise Gate** : Activez pour réduire le bruit de fond

## 🎨 Personnalisation

### Thèmes
- Thème sombre par défaut
- Support des thèmes personnalisés via CSS
- Couleurs d'accent personnalisables

### Audio
- Compression dynamique pour un son "loud & clear"
- Noise gate intelligent
- Support stéréo complet
- Monitoring en temps réel

## 🛠️ Build depuis les sources

### Prérequis de développement
- Visual Studio 2022 ou MinGW-w64
- CMake 3.16+
- Git

### Compilation
```bash
git clone https://github.com/votre-repo/discord-hybrid-client
cd discord-hybrid-client
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

### Build Windows (.exe)
```bash
# Script automatique
./build_windows.bat

# Ou manuellement
cmake --build . --config Release --target package
```

## 📁 Architecture

```
gorecord/
├── src/
│   ├── core/           # Modules core (réseau, Discord API)
│   ├── audio/          # Moteur audio (LibreDiscord + Abbadon)
│   ├── ui/             # Interface utilisateur moderne
│   ├── integration/    # Intégration des composants
│   └── main.cpp        # Point d'entrée
├── resources/          # Ressources (CSS, images, fonts)
├── build_windows.bat   # Script de build Windows
└── README.md
```

## 🔧 Modules

### Core (depuis LibreDiscord)
- **Gateway** : Connexion WebSocket Discord
- **Voice Gateway** : Gestion des canaux vocaux
- **RTP** : Transmission audio en temps réel
- **Auth** : Authentification et gestion des tokens

### Audio (hybride LibreDiscord + Abbadon)
- **Multi-backend** : Support de tous les backends audio
- **DSP** : Traitement audio avancé (compression, noise gate)
- **Low-latency** : Optimisations pour la latence minimale
- **Quality** : Audio "loud & clear" avec compression dynamique

### UI (depuis Abbadon)
- **Modern Design** : Interface épurée et réactive
- **Theming** : Support complet des thèmes personnalisés
- **Responsive** : Adaptation à toutes les tailles d'écran
- **Accessibility** : Support des raccourcis clavier

## 🎵 Audio "Loud & Clear"

Le client intègre un système audio avancé pour une qualité optimale :

- **Compression dynamique** : Égalise automatiquement les niveaux audio
- **Noise Gate** : Supprime le bruit de fond intelligent
- **EQ** : Égaliseur intégré pour personnaliser le son
- **Monitoring** : Écoute de votre propre voix en temps réel
- **Multi-channel** : Support stéréo complet

## 🚨 Avertissements

- **Respect des ToS** : Ce client respecte les conditions d'utilisation Discord
- **Token** : Gardez votre token privé et ne le partagez jamais
- **Anti-spam** : Évitez les actions répétitives pour ne pas déclencher les filtres Discord

## 📄 Licence

GPL-3.0 - Voir LICENSE pour plus de détails

## 🤝 Contribution

Les contributions sont les bienvenues ! Voir CONTRIBUTING.md pour les guidelines.

## 📞 Support

- GitHub Issues pour les bugs
- Discussions pour les questions
- Discord : [Serveur communautaire]

---

**Note** : Ce client est un projet communautaire et n'est pas affilié à Discord Inc.
