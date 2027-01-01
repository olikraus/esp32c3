# ESP32-C2 / ESP32-C3 Project Guidelines for AI Agents

## Build Guidelines
- **Full Rebuild / Clean Builds:** AI agents **MUST NOT** execute `idf.py build` if a complete project rebuild is expected (e.g., after `idf.py fullclean` or major configuration/target changes). In such cases, ask the user to execute `idf.py build`.
- **Incremental Source Changes:** AI agents are allowed to execute `idf.py build` only when minor modifications are made exclusively to code source files (`.c` or `.h`) and the expected build time / incremental compilation overhead is low.
