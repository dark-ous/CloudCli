<h1 align="center">CloudCli (<code>cloudctl</code>)</h1>

<p align="center">
  <b>A C++20 Google Drive command-line client built from scratch over TLS sockets, HTTP/1.1, and OAuth 2.0 with PKCE.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat&logo=cplusplus&logoColor=white" alt="C++20" />
  <img src="https://img.shields.io/badge/CMake-3.20%2B-064F8C?style=flat&logo=cmake&logoColor=white" alt="CMake 3.20+" />
  <img src="https://img.shields.io/badge/OpenSSL-TLS-721412?style=flat&logo=openssl&logoColor=white" alt="OpenSSL" />
  <img src="https://img.shields.io/badge/Auth-OAuth%202.0%20%2B%20PKCE-2EA44F?style=flat" alt="OAuth 2.0 + PKCE" />
  <img src="https://img.shields.io/badge/Networking-Asio-4D4D4D?style=flat" alt="Asio" />
</p>

<p align="center">
  <a href="#what-it-is"><b>What it is</b></a>
  &nbsp;·&nbsp;
  <a href="#commands"><b>Commands</b></a>
  &nbsp;·&nbsp;
  <a href="#how-it-works"><b>How it works</b></a>
  &nbsp;·&nbsp;
  <a href="#quick-start"><b>Quick start</b></a>
  &nbsp;·&nbsp;
  <a href="#current-limits"><b>Current limits</b></a>
</p>

---

## What it is

**CloudCli** (`cloudctl`) is a systems-programming Google Drive CLI written in **C++20** without high-level HTTP or cloud SDK wrappers. It implements its own **HTTP/1.1 client over TLS sockets** using **Asio** and **OpenSSL**, handles **OAuth 2.0 with PKCE** via a local loopback callback server, and routes commands through a polymorphic `ICommand` / `CommandRouter` architecture against the Google Drive REST API.

| Capability | Implementation |
| :--- | :--- |
| **OAuth 2.0 + PKCE** | Generates a 32-byte `RAND_bytes` verifier, derives a SHA-256 base64url challenge, opens a local loopback server on `:8080`, and exchanges the auth code for tokens |
| **Custom HTTP/1.1 over TLS** | Connects over `asio::ssl::stream<tcp::socket>`, serializes requests, parses status/headers, and decodes both `Content-Length` and `Transfer-Encoding: chunked` responses |
| **Drive File & Folder Ops** | Supports listing, recursive folder upload (`up`), chunked resumable file upload (`upload`), download (`get`), folder creation (`mkdir`), deletion (`rm`), path resolution (`pwd`), search (`find`), and sharing/permissions |
| **Zero Cloud SDKs** | Built directly on `Asio`, `OpenSSL`, `nlohmann/json`, and `std::filesystem` |

---

## Commands

Registered in [`CommandRouter`](src/cli/commandRouter.cpp):

| Command | Arguments | Description |
| :--- | :--- | :--- |
| `cloudctl login` | — | Launches OAuth 2.0 + PKCE login, captures the callback on port `8080`, and saves `tokens.json` |
| `cloudctl whoami` | — | Fetches authenticated Google Drive user metadata |
| `cloudctl ls` | `[folderId] [-file \| -folder]` | Lists items in `root` or the specified folder ID |
| `cloudctl mkdir` | `<name>` | Creates a folder in Google Drive |
| `cloudctl upload` | `<filePath>` | Uploads a file to `root` via Google Drive resumable upload |
| `cloudctl up` | `<folderPath>` | Recursively creates remote folders and uploads directory contents |
| `cloudctl get` | `<fileId>` | Downloads a file by Google Drive file ID |
| `cloudctl rm` | `<fileId>` | Deletes a file or folder by ID |
| `cloudctl share` | `<fileId>` | Fetches sharing status and `webViewLink` for an item |
| `cloudctl perm` | `<fileId> --type <t> --role <r> [--email <addr>]` | Grants Drive permissions on a file or folder |
| `cloudctl pwd` | `<itemId>` | Resolves parent folders for an item ID |
| `cloudctl find` | `<itemType> [itemName]` | Searches Drive items by type/name |
| `cloudctl version` | — | Prints `CloudCtl v0.1.0` |
| `cloudctl help` | — | Prints CLI usage summary |

---

## How it works

```text
  cloudctl <command>
         │
         ▼
   CommandRouter ──► ICommand implementation
                          │
        ┌─────────────────┴─────────────────┐
        ▼                                   ▼
   authManager / OAuthClient           DriveClient
   ├─ PKCE verifier & SHA-256          ├─ Resumable upload & folder ops
   ├─ Loopback HTTP server (:8080)     ├─ Query & parent path lookup
   └─ Token exchange -> tokens.json    └─ HttpClient (Asio + OpenSSL TLS)
```

- **Auth configuration:** [`authManager.cpp`](src/auth/authManager.cpp) reads `CLOUDCLI_GOOGLE_CLIENT_ID` (required), `CLOUDCLI_GOOGLE_CLIENT_SECRET` (optional), and `CLOUDCLI_REDIRECT_URI` (defaults to `http://localhost:8080/callback`) from environment variables.
- **Networking:** [`HttpClient.cpp`](src/network/HttpClient.cpp) manages TLS sockets, HTTP header parsing, and chunked / `Content-Length` body decoding.

---

## Quick start

### Prerequisites

- **C++20 compiler** (`g++` 11+ or `clang++` 14+)
- **CMake 3.20+**
- **OpenSSL** development headers (`libssl-dev`)
- **Asio** (standalone headers) and **nlohmann/json** headers on your include path

### 1. Build

```bash
git clone https://github.com/dark-ous/CloudCli.git
cd CloudCli
cmake -S . -B build
cmake --build build -j
```

### 2. Configure Google OAuth credentials

Create a **Desktop app** OAuth 2.0 client in [Google Cloud Console](https://console.cloud.google.com/apis/credentials) with redirect URI `http://localhost:8080/callback` (see [`.env.example`](.env.example)):

```bash
export CLOUDCLI_GOOGLE_CLIENT_ID="your-client-id.apps.googleusercontent.com"
# Optional, only if required by your OAuth client configuration:
export CLOUDCLI_GOOGLE_CLIENT_SECRET="your-client-secret"
export CLOUDCLI_REDIRECT_URI="http://localhost:8080/callback"
```

### 3. Authenticate and run

```bash
./build/cloudctl login
./build/cloudctl ls
./build/cloudctl upload notes.pdf
```

---

## Repository layout

```text
CloudCli/
├── include/
│   ├── auth/                # AuthorizationUrlBuilder, OAuthClient, PKCE, TokenFetch, authManager
│   ├── cli/                 # CommandRouter
│   ├── commands/            # ICommand + 14 CLI command headers
│   ├── core/                # Logger
│   ├── localserver/         # Loopback OAuth callback server
│   ├── network/             # HttpClient + DriveClient
│   └── utils/               # URL encoding & helpers
├── src/                     # C++20 implementations + main.cpp
├── .env.example             # OAuth environment variable template
├── CMakeLists.txt           # C++20 build target (cloudctl)
└── todo.txt                 # Planned features & known work items
```

---

## Current limits

- **Prototype / early-stage:** Built as a hands-on systems and networking project; there is no automated test suite yet.
- **Token storage & refresh:** `login` writes `tokens.json` in the current working directory and `refreshToken()` / `isLoggedIn()` are not fully wired yet.
- **TLS & state hardening:** `HttpClient` does not configure custom root CA verification or validate the OAuth `state` parameter on callback, and edge cases remain in chunked upload retry handling, `ls` flags, and `find` name filtering (see [`todo.txt`](todo.txt)).
