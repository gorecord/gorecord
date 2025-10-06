/**
 * Module plateforme - Gestion des spécificités Windows
 */

#pragma once

#include <string>

namespace Platform {

/**
 * Initialise la plateforme (fonts, locale, etc.)
 */
void Initialize();

/**
 * Nettoie les ressources de la plateforme
 */
void Shutdown();

/**
 * Chemins de configuration
 */
std::string GetConfigPath();
std::string GetResourcePath();
std::string GetCachePath();
std::string GetLogPath();

/**
 * Configuration des polices Windows
 */
void SetupFonts();

/**
 * Détection de l'OS
 */
bool IsWindows();
bool IsLinux();
bool IsMacOS();

} // namespace Platform
