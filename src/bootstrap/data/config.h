#pragma once

constexpr char config[200] =
    "[User]\n"
    "name=Guest\n\n"
    "[History]\n"
    "history=enable\n"
    "max_commands=500\n\n"
    "[Database]\n"
    "max_tables=10\n\n"
    "[Tables]\n"
    "current=main\n"
    "max_size=10MiB\n\n"
    "[Location]\n"
    "config_path=/.config/stash/\n"
    "storage_path=/.local/share/stash/";
