# Using QMD – Quick Guide

Repository:  
https://github.com/tobi/qmd

QMD is a CLI tool for managing, indexing, and semantically searching Markdown, code, and configuration files using vector embeddings.

---

## Requirements

- **macOS / Linux / WSL**
- **Bun** (JavaScript runtime & package manager)
- Access to a supported embedding backend (local by default or configured via QMD)

---

## Step 1: Install Bun

If Bun is not installed yet:

```bash
curl -fsSL https://bun.sh/install | bash
```

Restart your terminal or reload your shell configuration if necessary.

Verify installation:

```bash
bun --version
```

---

## Step 2: Install QMD

```bash
bun install -g https://github.com/tobi/qmd
```

Verify installation:

```bash
qmd --help
```

---

## Step 3: Set up a QMD Collection

A **collection** is a logical group of related files (e.g. a project, notes, or a codebase).

### Example: Create a collection with an explicit path and file mask

```bash
qmd collection add . \
  --name emotion-control \
  --mask "**/*.{md,cpp,h,py,yaml}"
```

**Explanation:**
- `.` → current directory
- `--name` → custom collection name
- `--mask` → glob pattern for indexed files

---

## Step 4: Generate Vector Embeddings

Create semantic embeddings for all indexed files:

```bash
qmd embed
```

**Defaults:**
- 800 tokens per chunk
- 15% overlap

---

## Step 5: Check Status

```bash
qmd status
```

Displays:
- Number of indexed files
- Embedding status
- Collection information

---

## Collection Management

### List all collections
```bash
qmd collection list
```

### Remove a collection
```bash
qmd collection remove myproject
```

### Rename a collection
```bash
qmd collection rename myproject my-project
```

---

## List Files in a Collection

```bash
qmd ls notes
qmd ls notes/subfolder
```

Useful to verify that all expected files are included.

---

## Updating Embeddings

### Force re-embed all documents
```bash
qmd embed -f
```

### Incremental update (recommended)
```bash
qmd update
```

➡️ Ideal after code or content changes, as only modified files are reprocessed.

---

## MCP (Model Context Protocol) Integration

QMD can run as an MCP server, for example to integrate with AI tools or editors.

### Example `mcpServers` configuration

```json
{
  "mcpServers": {
    "qmd": {
      "command": "qmd",
      "args": ["mcp"]
    }
  }
}
```

This allows compatible clients (e.g. LLM-based tools) to directly access QMD collections.

---

## Typical Workflow (Short Version)

1. Create a collection  
2. Run `qmd embed`  
3. Work on files / make changes  
4. Run `qmd update`  
5. Perform semantic search or query via MCP