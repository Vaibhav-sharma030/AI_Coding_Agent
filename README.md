# AI Coding Agent (C++)

A command-line AI coding assistant built in **C++** that integrates with Large Language Models (LLMs) using **tool calling**. The agent can autonomously read files, create or modify files, execute shell commands, and iteratively communicate with the model until a final response is generated.

This project demonstrates the core architecture behind modern AI coding assistants such as Claude Code, Cursor, and other agentic development tools.

---

## ✨ Features

- 🤖 OpenRouter Chat Completions API integration
- 🔧 LLM Tool Calling support
- 📖 Read Tool (Read files from the local filesystem)
- ✍️ Write Tool (Create or overwrite files)
- 💻 Bash Tool (Execute shell commands)
- 🔄 Autonomous Agent Loop
- 📂 File system operations
- ⚡ JSON request/response parsing
- 🛡️ Error handling for invalid tool calls and missing files
- 🖥️ Cross-platform CMake build system

---

# Architecture

```
                    +----------------+
                    |     User       |
                    +----------------+
                            |
                            ▼
                  +---------------------+
                  |   AI Coding Agent   |
                  |       (C++)         |
                  +---------------------+
                            |
                            ▼
               OpenRouter Chat Completion API
                            |
                            ▼
                     +--------------+
                     |     LLM      |
                     +--------------+
                            |
                 Tool Call (JSON Response)
                            |
        +-------------------+-------------------+
        |                   |                   |
        ▼                   ▼                   ▼
   Read Tool          Write Tool          Bash Tool
        |                   |                   |
        +-------------------+-------------------+
                            |
                     Tool Execution Result
                            |
                            ▼
                     Returned to the LLM
                            |
                            ▼
                     Final Response
                            |
                            ▼
                          User
```

---

# How It Works

1. The user enters a prompt in the terminal.

2. The application sends the prompt to the LLM through the OpenRouter Chat Completions API.

3. If the model requests a tool, the agent:

   - parses the JSON tool call
   - executes the requested tool locally
   - captures the output
   - sends the tool result back to the model

4. The model continues reasoning using the tool output.

5. This loop continues until the model returns a final natural language response.

This architecture closely resembles the execution flow used by modern AI coding assistants.

---

# Supported Tools

## Read Tool
## Write Tool
## Bash Tool
