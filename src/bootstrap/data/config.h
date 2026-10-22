#pragma once

constexpr char config[] =
    "[User]\n"
    "name=Guest\n\n"
    "[History]\n"
    "status=enable\n"
    "commands=500\n\n"
    "[Tables]\n"
    "current=main\n"
    "primary=main\n"
    "quantity=1\n"
    "limit=10\n"
    "size=10MiB\n\n"
    "[Location]\n"
    "config=/.config/stash/\n"
    "storage=/.local/share/stash/";
