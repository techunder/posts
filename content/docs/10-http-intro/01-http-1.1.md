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
  发布时间：2026-12-08 | 更新时间：2026-12-08
</div>
{{< katex />}}

# Chunked

## Chunked Download

Request:
```text
GET /download HTTP/1.1\r\n
Host: example.com\r\n
Accept: text/plain\r\n
\r\n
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

# Range

## Basic


