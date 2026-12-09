---
title: "HTTP 1.1"
weight: 1
bookCollapseSection: false
draft: false
---
<!-- Copyright © 2026 Techunder (Guanhua Liu) | All Rights Reserved | https://techunder.tech | Email: techunder@163.com -->
<div class="page-title">HTTP 1.1</div>
<div class="page-info">
   <span class="organized-tag">整理</span>
  发布时间：2026-12-08 | 更新时间：2026-12-09
</div>
{{< katex />}}

# Chunked

## Chunked Download

Request:
```http
GET /download HTTP/1.1
Host: example.com
Accept: text/plain

```

The request has no `Transfer-Encoding` header. The chunked framing is applied by the server to the response, because the length of the resource is not known in advance (e.g. it is generated on the fly).

Response:
```http
HTTP/1.1 200 OK\r\n
Date: Tue, 08 Dec 2026 03:00:00 GMT\r\n
Server: example-server\r\n
Transfer-Encoding: chunked\r\n
Content-Type: text/plain; charset=utf-8\r\n
\r\n
<length in hex>\r\n
<raw chunk data>\r\n
<length in hex>\r\n
<raw chunk data>\r\n
...
0\r\n\r\n
```

Body example:
```text
4\r\n
Wiki\r\n
5\r\n
pedia\r\n
e\r\n
 in\r\n\r\nchunks.\r\n
0\r\n
\r\n
```
The full data being transfered is:
```text
Wikipedia in

chunks.
```

## Chunked Upload
Request:
```text
POST /upload HTTP/1.1\r\n
Host: example.com\r\n
Content-Type: text/plain; charset=utf-8\r\n
Transfer-Encoding: chunked\r\n
\r\n
4\r\n
Wiki\r\n
5\r\n
pedia\r\n
e\r\n
 in\r\n\r\nchunks.\r\n
0\r\n
\r\n
```

The request body is framed in exactly the same way as the response body: a sequence of `chunk-size [ chunk-ext ] CRLF chunk-data CRLF` blocks terminated by the last chunk `0\r\n`. `Content-Length` is absent, the chunked framing itself delimits the body. A client uses it when the payload length is not known in advance (e.g. streaming an upload).

## Extension

The chunk may have optional chunk extension:
```text
4\r\n
Wiki\r\n
5;foo=bar\r\n
pedia\r\n
e\r\n
 in\r\n\r\nchunks.\r\n
0\r\n
\r\n
```

## Trailer

It is possible to add Trailer headers:

Response
```http
HTTP/1.1 200 OK\r\n
Transfer-Encoding: chunked\r\n
Trailer: X-Checksum\r\n
\r\n
4\r\n
Wiki\r\n
5\r\n
pedia\r\n
e\r\n
 in\r\n\r\nchunks.\r\n
0\r\n
X-Checksum: abc123\r\n
\r\n
```

## Server Example

{{% details title="The python code that serve the above examples" open=false %}}
```python
# Serve the chunked transfer coding examples shown above.
#
#   python3 chunked_server.py
#   curl -v http://127.0.0.1:8000/chunked
#   curl -v http://127.0.0.1:8000/chunked-ext
#   curl -v http://127.0.0.1:8000/chunked-trailer

import hashlib
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

HOST, PORT = "127.0.0.1", 8000

# The chunks used by the examples above, they carry "Wikipedia in\r\n\r\nchunks."
CHUNKS = [b"Wiki", b"pedia", b" in\r\n\r\nchunks."]


def encode_chunk(data: bytes, ext: str = "") -> bytes:
    # chunk = chunk-size [ chunk-ext ] CRLF chunk-data CRLF
    return b"%x%s\r\n" % (len(data), ext.encode()) + data + b"\r\n"


def encode_last_chunk(trailer: str = "") -> bytes:
    # last-chunk   = 1*("0") [ chunk-ext ] CRLF
    # chunked-body = *chunk last-chunk trailer-section CRLF
    return b"0\r\n" + trailer.encode() + b"\r\n"


class ChunkedHandler(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"  # chunked framing requires a persistent connection
    server_version = "example-server"

    def version_string(self):
        return self.server_version

    def begin_chunked(self, trailer_fields=None):
        self.send_response(200)
        self.send_header("Transfer-Encoding", "chunked")
        self.send_header("Content-Type", "text/plain; charset=utf-8")
        if trailer_fields:
            # announce the trailer fields before the body is sent
            self.send_header("Trailer", ", ".join(trailer_fields))
        self.end_headers()

    def do_GET(self):
        if self.path == "/chunked-ext":
            self.begin_chunked()
            self.wfile.write(encode_chunk(CHUNKS[0]))
            self.wfile.write(encode_chunk(CHUNKS[1], ext=";foo=bar"))
            self.wfile.write(encode_chunk(CHUNKS[2]))
            self.wfile.write(encode_last_chunk())
        elif self.path == "/chunked-trailer":
            self.begin_chunked(["X-Checksum"])
            for chunk in CHUNKS:
                self.wfile.write(encode_chunk(chunk))
            digest = hashlib.md5(b"".join(CHUNKS)).hexdigest()
            self.wfile.write(encode_last_chunk(f"X-Checksum: {digest}\r\n"))
        elif self.path == "/chunked":
            self.begin_chunked()
            for chunk in CHUNKS:
                self.wfile.write(encode_chunk(chunk))
            self.wfile.write(encode_last_chunk())
        else:
            self.send_error(404)

    def log_message(self, fmt, *args):
        print(f"[{self.log_date_time_string()}] {fmt % args}")


if __name__ == "__main__":
    server = ThreadingHTTPServer((HOST, PORT), ChunkedHandler)
    print(f"serving on http://{HOST}:{PORT} (ctrl-c to stop)")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nbye")
    finally:
        server.server_close()
```

The raw bytes on the wire are exactly the examples above (`--raw` keeps the chunked framing, `cat -A` shows the CRLF as `^M$`):
```bash
$ curl -i -s --raw http://127.0.0.1:8000/chunked | cat -A
HTTP/1.1 200 OK^M$
Server: example-server^M$
Date: Tue, 08 Dec 2026 08:17:44 GMT^M$
Transfer-Encoding: chunked^M$
Content-Type: text/plain; charset=utf-8^M$
^M$
4^M$
Wiki^M$
5^M$
pedia^M$
e^M$
 in^M$
^M$
chunks.^M$
0^M$
^M$
```
{{% /details %}}

---

# Range

The `Range` request header asks the server for a part of the resource only. The server answers with `206 Partial Content` instead of `200 OK` and describes the enclosed bytes with the `Content-Range` response header.

The examples below use a 50 bytes resource:

```text
0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMN
```

## Basic

Request:
```http
GET /range/demo HTTP/1.1
Host: example.com
Range: bytes=10-19

```

Response:

```http
HTTP/1.1 206 Partial Content\r\n
Server: example-server\r\n
Date: Tue, 08 Dec 2026 03:00:00 GMT\r\n
Accept-Ranges: bytes\r\n
Content-Type: text/plain; charset=utf-8\r\n
Content-Range: bytes 10-19/50\r\n
Content-Length: 10\r\n
\r\n
abcdefghij
```

- `Range: bytes=<first>-<last>`: the requested byte range. The offsets are zero based and both ends are inclusive, so `bytes=10-19` asks for 10 bytes.
- `Accept-Ranges: bytes`: the server advertises that it supports byte range requests, a server that supports no range unit at all may send `Accept-Ranges: none`.
- `Content-Range: bytes <first>-<last>/<complete length>`: the range enclosed by this response and the total length of the resource. The complete length is `*` when the server does not know it.
- `Content-Length: <length>`: the length of the data transferred by this response only, not the total length of the resource.

A server is free to ignore the `Range` header and answer with the whole resource and `200 OK`, so a client has to be prepared for both. The `Range` header field is also ignored when the request method is not `GET`.

## Suffix Range

Request the last 20 bytes:
```http
GET /range/demo HTTP/1.1
Host: example.com
Range: bytes=-20

```

Response:

```http
HTTP/1.1 206 Partial Content\r\n
Server: example-server\r\n
Date: Tue, 08 Dec 2026 03:00:00 GMT\r\n
Accept-Ranges: bytes\r\n
Content-Type: text/plain; charset=utf-8\r\n
Content-Range: bytes 30-49/50\r\n
Content-Length: 20\r\n
\r\n
uvwxyzABCDEFGHIJKLMN
```

The `Range` header field accepts an open ended range `bytes=10-` as well, it asks for everything from the offset 10 to the end of the resource.

## Unsatisfiable Range

A range that does not overlap the resource at all is unsatisfiable, the server answers `416 Range Not Satisfiable` and reports the current length of the resource.

Request:

```http
GET /range/demo HTTP/1.1
Host: example.com
Range: bytes=60-70

```

Response:

```http
HTTP/1.1 416 Range Not Satisfiable\r\n
Server: example-server\r\n
Date: Tue, 08 Dec 2026 03:00:00 GMT\r\n
Content-Range: bytes */50\r\n
Content-Length: 0\r\n
\r\n
```
## Multipart

Several ranges can be requested in one header field, the answer is then a `multipart/byteranges` payload with one body part per range.

Request:
```http
GET /range/demo HTTP/1.1
Host: example.com
Range: bytes=0-9,20-29
```

Response:

```http
HTTP/1.1 206 Partial Content\r\n
Server: example-server\r\n
Date: Tue, 08 Dec 2026 03:00:00 GMT\r\n
Accept-Ranges: bytes\r\n
Content-Type: multipart/byteranges; boundary=THIS_SEP\r\n
Content-Length: 208\r\n
\r\n
--THIS_SEP\r\n
Content-Type: text/plain; charset=utf-8\r\n
Content-Range: bytes 0-9/50\r\n
\r\n
0123456789\r\n
--THIS_SEP\r\n
Content-Type: text/plain; charset=utf-8\r\n
Content-Range: bytes 20-29/50\r\n
\r\n
klmnopqrst\r\n
--THIS_SEP--\r\n
```

Each body part carries its own `Content-Range` header field, the header section of the response must not carry a `Content-Range` header field of its own. The `Content-Length` is the length of the whole multipart body, not the length of a single part. The CRLF in front of every boundary delimiter belongs to the delimiter itself.

## If-Range

A client that already holds a part of the resource can use `If-Range` to ask for the bytes of the version it already has, the value is an entity tag (ETag) or an HTTP date (ETag first, HTTP-date/Last-Modified only as a fallback when the server sent no ETag):

```http
GET /range/demo HTTP/1.1
Host: example.com
Range: bytes=10-19
If-Range: "a1b2c3"

```

If the validator still matches the current representation, the server answers `206 Partial Content` as usual. If it does not match, the representation changed, so the server ignores the `Range` header field and answers with the whole resource and `200 OK`.

## Server Example

{{% details title="The python code that serve the above examples" open=false %}}
```python
# Serve the range request examples shown above.
#
#   python3 range_server.py
#   curl -v http://127.0.0.1:8000/range/demo
#   curl -v -H "Range: bytes=10-19" http://127.0.0.1:8000/range/demo
#   curl -v -H "Range: bytes=-20" http://127.0.0.1:8000/range/demo
#   curl -v -H "Range: bytes=30-" http://127.0.0.1:8000/range/demo
#   curl -v -H "Range: bytes=0-9,20-29" http://127.0.0.1:8000/range/demo
#   curl -v -H "Range: bytes=60-70" http://127.0.0.1:8000/range/demo

from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

HOST, PORT = "127.0.0.1", 8000

# The 50 bytes resource used by the examples above.
RESOURCE = b"0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMN"
BOUNDARY = "THIS_SEP"


def parse_ranges(spec, size):
    # Parse a "bytes=..." range set into a list of (first, last) pairs,
    # the ranges that do not overlap the resource are dropped.
    ranges = []
    for item in spec.split(","):
        item = item.strip()
        if item.startswith("-"):
            # suffix range: the last N bytes
            length = int(item[1:])
            if length <= 0:
                continue
            first = max(0, size - length)
            last = size - 1
        else:
            first_str, _, last_str = item.partition("-")
            first = int(first_str)
            # an open ended range goes up to the end of the resource
            last = int(last_str) if last_str else size - 1
            last = min(last, size - 1)
            if first > last:
                continue
        ranges.append((first, last))
    return ranges


class RangeHandler(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"
    server_version = "example-server"

    def version_string(self):
        return self.server_version

    def send_full(self):
        self.send_response(200)
        self.send_header("Accept-Ranges", "bytes")
        self.send_header("Content-Type", "text/plain; charset=utf-8")
        self.send_header("Content-Length", str(len(RESOURCE)))
        self.end_headers()
        self.wfile.write(RESOURCE)

    def do_GET(self):
        if self.path != "/range/demo":
            self.send_error(404)
            return

        size = len(RESOURCE)
        range_header = self.headers.get("Range")
        if not range_header:
            self.send_full()
            return

        unit, _, spec = range_header.partition("=")
        if unit.strip().lower() != "bytes":
            # an unknown range unit has to be ignored
            self.send_full()
            return

        ranges = parse_ranges(spec, size)
        if not ranges:
            # none of the requested ranges overlaps the resource
            self.send_response(416, "Range Not Satisfiable")
            self.send_header("Content-Range", f"bytes */{size}")
            self.send_header("Content-Length", "0")
            self.end_headers()
            return

        if len(ranges) == 1:
            first, last = ranges[0]
            body = RESOURCE[first:last + 1]
            self.send_response(206)
            self.send_header("Accept-Ranges", "bytes")
            self.send_header("Content-Type", "text/plain; charset=utf-8")
            self.send_header("Content-Range", f"bytes {first}-{last}/{size}")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)
            return

        # several ranges: one body part per range
        parts = []
        for first, last in ranges:
            parts.append(
                f"--{BOUNDARY}\r\n".encode()
                + b"Content-Type: text/plain; charset=utf-8\r\n"
                + f"Content-Range: bytes {first}-{last}/{size}\r\n".encode()
                + b"\r\n"
                + RESOURCE[first:last + 1]
                + b"\r\n"
            )
        body = b"".join(parts) + f"--{BOUNDARY}--\r\n".encode()
        self.send_response(206)
        self.send_header("Accept-Ranges", "bytes")
        self.send_header("Content-Type", f"multipart/byteranges; boundary={BOUNDARY}")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)


if __name__ == "__main__":
    server = ThreadingHTTPServer((HOST, PORT), RangeHandler)
    print(f"serving on http://{HOST}:{PORT} (ctrl-c to stop)")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nbye")
    finally:
        server.server_close()
```
{{% /details %}}
