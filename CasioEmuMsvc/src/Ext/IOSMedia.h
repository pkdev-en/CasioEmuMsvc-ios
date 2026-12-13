#pragma once
// iOS counterparts of the Android helpers in ScreenOutput.cpp
// (MediaStore screenshot save, clipboard copy, MediaCodec MP4 recording).
// Implemented in IOSMedia.mm (Objective-C++, ARC). Pixel data is RGBA, byte order R,G,B,A.
#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

extern "C" {
// Saves the image to the Photos library (async, add-only permission). Returns true if the request was started.
bool iosSaveImageToPhotos(const uint8_t* rgba, int width, int height, int pitch);
// Puts the image on the system clipboard (UIPasteboard).
bool iosCopyImageToClipboard(const uint8_t* rgba, int width, int height, int pitch);
// Adds a finished video file to the Photos library (async).
bool iosSaveVideoToPhotos(const char* path);

// H.264/MP4 writer. Create returns nullptr on failure. Width/height are rounded down to even numbers.
void* iosVideoWriterCreate(const char* path, int width, int height, int fps);
bool iosVideoWriterAppendRGBA(void* writer, const uint8_t* rgba, int pitch);
// Finishes the file (blocks up to ~5 s), saves it to Photos and frees the writer.
bool iosVideoWriterFinish(void* writer);

// Blocking HTTPS GET through NSURLSession (call from a worker thread, never the UI thread).
// Returns the HTTP status code, or -1 on network error / timeout / response larger than 1 MB.
// The response body is stored in *body.
int iosHttpGet(const char* url, int timeoutSeconds, std::string* body);

// Blocking HTTPS POST through NSURLSession (worker thread only). Sends `body` with the given
// Content-Type; `sentryAuth` (may be null) is sent as the X-Sentry-Auth header. Used by the
// Sentry transport. Returns the HTTP status code, or -1 on network error / timeout.
int iosHttpPost(const char* url, const char* contentType, const char* sentryAuth,
                const char* body, size_t length, int timeoutSeconds);

// Blocking HTTPS POST through NSURLSession for the online model API (worker thread only).
// `headers` is `header_count` strings, each "Name: Value" (no trailing CRLF). On success
// (return value >= 0, the HTTP status code) the out_* parameters are filled from the
// response: content type, the three X-CasioEmu-Server-* headers (case-insensitive lookup,
// via NSHTTPURLResponse) and the raw body. Returns -1 on network error or timeout, in which
// case none of the out_* parameters are touched.
int iosOnlineApiRequest(const char* url, const char* body, size_t body_length,
                         const char* user_agent, const char* const* headers, size_t header_count,
                         std::string* out_content_type, std::string* out_server_key_id,
                         std::string* out_server_timestamp, std::string* out_server_signature,
                         std::vector<std::uint8_t>* out_body);
}