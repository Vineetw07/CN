# Experiment 18: 3-Client Turn-Synchronized TCP Chat

## Objective
Build a multithreaded, turn-synchronized TCP chat server (`ChatServer.java`) and client (`ChatClient.java`) on port `5000` where **3 clients** take turns replying in strict order (`Client 1 -> Client 2 -> Client 3`), blocking out-of-turn messages with a server error.

## Java Code
- [ChatServer.java](ChatServer.java) — Listens on TCP port `5000`, accepts 3 clients (`Client 1`, `Client 2`, `Client 3`), spawns 3 handler threads sharing a `synchronized` lock, enforces turn order, and broadcasts round summaries.
- [ChatClient.java](ChatClient.java) — Prompts for server IP (`127.0.0.1` on Enter), connects on port `5000`, prints server messages in a background thread, and sends typed lines (`exit` to quit).

---

## How the 3-Client Turn Order Works
1. **Connect 3 Clients:** The server waits until `Client 1`, `Client 2`, and `Client 3` connect, sending `[Server]: You are connected as Client X. (X/3 connected)` to each.
2. **Round Starts (`Round 1`):** `Client 1` receives `[Action]: It is your turn! Enter your message:` while `Client 2` and `Client 3` receive `[Wait]: Please wait for Client 1 to reply...`.
3. **Strict Turn Order (`1 -> 2 -> 3`):**
   - When the active client sends a message, the server broadcasts `[Round <r>] Client <id>: <text>` to all 3 clients and advances the turn to the next client.
   - After `Client 3` replies, the server broadcasts `=== Round <r> Complete ===` with all 3 messages, increments the round counter, and gives the turn back to `Client 1`.
4. **Out-of-Turn Error Demo:** If `Client 2` or `Client 3` sends a message when it is `Client 1`'s turn, the server replies **only** to that client with:
   `[Server Error]: Cannot reply! Client 1 must reply first.`
   and does **not** advance the turn.

---

## Run in VS Code Terminal
```powershell
javac ChatServer.java ChatClient.java

# Terminal 1 (Server):
java ChatServer

# Terminals 2, 3, and 4 (3 Clients - press Enter for 127.0.0.1):
java ChatClient
```

---

## Connections, Required Components & Setup

| Component | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs `ChatServer` / `ChatClient` | — | — | VS Code Terminal |
| `ChatServer` | 3-Client Turn-Synchronized Server | `TCP` | `0.0.0.0:5000` | Npcap Loopback / LAN |
| `ChatClient` (x3) | `Client 1`, `Client 2`, `Client 3` | `TCP` | `127.0.0.1:5000` | Npcap Loopback / LAN |
| **Wireshark + Npcap** | Captures TCP chat session | — | Filter: `tcp.port == 5000` | Adapter for loopback traffic |

---

## Wireshark Analysis
- **Display Filter:** `tcp.port == 5000`
- **Observed Traffic:** 3-way handshake (`[SYN]`, `[SYN, ACK]`, `[ACK]`), welcome greetings, turn prompts, client chat messages, and round summaries (`[PSH, ACK]`).

![Wireshark Capture - Multithreaded TCP Chat Session (Course PDF)](tcp_chat_pdf_wireshark.png)

![Wireshark Capture - TCP Chat Broadcast Relay](tcp_chat_wireshark.png)

![Wireshark Capture - Full TCP Chat Session Filter](tcp_chat_full_session_wireshark.png)
