#include "config.h"

#include "LittleFS.h"

bool Config::initialized = false;

ConfigObject Config::config = {
    {0, 0},
    {0, 0},
    {UINT32_MAX, UINT32_MAX},
    {UINT32_MAX, UINT32_MAX}
};

void Config::initialize() {
    LittleFSConfig cfg;
    cfg.setAutoFormat(false);
    LittleFS.setConfig(cfg);

    LittleFS.begin();
    initialized = true;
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

    File f = LittleFS.open(CONFIG_FILE_NAME, "r");
    if (!f) {
        // no config...
        return &config;
    }

    size_t len = f.read((uint8_t*) &Config::config, sizeof(Config));
    f.close();

    if (len != sizeof(Config)) {
        // Config layout change, resave
        saveConfig();
    }

    return &config;
}

void Config::saveConfig() {
    if (!initialized) {
        // I hope this never gets called?
        initialize();
    }

    File f = LittleFS.open(CONFIG_FILE_NAME, "w");
    if (!f) {
        // we are screwed
        return;
    }

    f.write((uint8_t*) &Config::config, sizeof(Config));
    f.close();
}
