# Experiment 12: TCP Berkeley Sockets — Audio & Video Media Transfer

## Objective
Transfer binary multimedia files (`.wav` audio and `.mp4` video) reliably over TCP stream sockets using `std::ios::binary` chunked streaming, and verify zero-corruption delivery via SHA-256 checksums and Wireshark.

## Theory & Concepts
- **Binary File Mode (`ios::binary`):** Prevents CRLF newline translation (`\n` $\leftrightarrow$ `\r\n`) on Windows that would corrupt binary audio/video headers.
- **Metadata Synchronization:** Client transmits filename and exact byte length prior to streaming 4 KB chunks.
- **Byte-Exact Framing:** Receiver tracks accumulated byte count against the advertised size so binary streams terminate deterministically.

## C++ Code
- **Media Server:** [cpp/tcp_media_server.cpp](cpp/tcp_media_server.cpp)
- **Media Client:** [cpp/tcp_media_client.cpp](cpp/tcp_media_client.cpp)
- **Sample Assets:** [cpp/sample_audio.wav](cpp/sample_audio.wav), [cpp/sample_video.mp4](cpp/sample_video.mp4)

### Compile & Run
```powershell
g++ -std=c++11 cpp/tcp_media_server.cpp -o tcp_media_server.exe -lws2_32
g++ -std=c++11 cpp/tcp_media_client.cpp -o tcp_media_client.exe -lws2_32
# Terminal 1:
.\tcp_media_server.exe
# Terminal 2:
.\tcp_media_client.exe
```

## Wireshark & Connections Documentation
- [wireshark_analysis.md](wireshark_analysis.md) — TCP stream dissection and multimedia capture screenshot.
- [connections_and_setup.md](connections_and_setup.md) — Required components, socket port mapping, and SHA-256 verification steps.
- [images/tcp_media_wireshark.png](images/tcp_media_wireshark.png) — Reference Wireshark packet capture.
