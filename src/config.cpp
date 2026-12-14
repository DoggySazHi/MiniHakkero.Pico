#include "config.h"

#include "LittleFS.h"

bool Config::initialized = false;
bool Config::mounted = false;
bool Config::loadedFromFile = false;

ConfigObject Config::config = {
    {0, 0},
    {UINT32_MAX, UINT32_MAX},
    {UINT32_MAX, UINT32_MAX}
};

void Config::initialize() {
    LittleFSConfig cfg;
    cfg.setAutoFormat(false);
    LittleFS.setConfig(cfg);

    mounted = LittleFS.begin();
    if (!mounted) {
        // we have garbage!
        mounted = LittleFS.format() && LittleFS.begin();
    }
    initialized = true;
}

bool Config::isMounted() {
    return mounted;
}

bool Config::hasSavedConfig() {
    return loadedFromFile;
}

ConfigObject* Config::loadConfig() {
    return loadConfig(false);
}

ConfigObject* Config::loadConfig(bool reread) {
    if (initialized && !reread) {
        // already initialized
        return &config;
    }

    if (!initialized) {
        initialize();
    }

    loadedFromFile = false;

    if (!mounted) {
        return &config;
    }

    File f = LittleFS.open(CONFIG_FILE_NAME, "r");
    if (!f) {
        // no config...
        return &config;
    }

    ConfigObject fileConfig;
    size_t len = f.read((uint8_t*) &fileConfig, sizeof(ConfigObject));
    f.close();

    if (len != sizeof(ConfigObject)) {
        return &config;
    }

    config = fileConfig;
    loadedFromFile = true;
    return &config;
}

bool Config::saveConfig() {
    if (!initialized) {
        // I hope this never gets called?
        initialize();
    }

    if (!mounted) {
        return false;
    }

    File f = LittleFS.open(CONFIG_FILE_NAME, "w");
    if (!f) {
        // we are screwed
        return false;
    }

    size_t len = f.write((uint8_t*) &Config::config, sizeof(ConfigObject));
    f.close();

    return len == sizeof(ConfigObject);
}

bool Config::deleteConfig() {
    if (!initialized) {
        initialize();
    }

    if (!mounted) {
        return false;
    }

    if (!LittleFS.exists(CONFIG_FILE_NAME)) {
        return false;
    }

    bool deletedSuccessfully = LittleFS.remove(CONFIG_FILE_NAME);
    if (deletedSuccessfully) {
        loadedFromFile = false;
    }

    return deletedSuccessfully;
}
