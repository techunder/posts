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
  发布时间：2026-12-04 | 更新时间：2026-12-04
</div>
{{< katex />}}

# Chunked

```
HTTP/1.1 200 OK
Date: Tue, 08 Dec 2026 03:00:00 GMT
Server: example-server
Transfer-Encoding: chunked
Content-Type: text/plain; charset=utf-8
\r\n
<length in hex>\r\n
<chunked-data>\r\n
<length in hex>\r\n
<chunked-data>\r\n
...
0\r\n\r\n
```

Body example:
```
4\r\n
Wiki\r\n
5\r\n
pedia\r\n
e\r\n
 in\r\n\r\nchunks.\r\n
0\r\n
\r\n
```
Which the full data being transfered is:
```
Wikipedia in

chunks.
```

---

The chunk may have optional extension:
```
4\r\n
Wiki\r\n
5;foo=bar\r\n
pedia\r\n
e\r\n
 in\r\n\r\nchunks.\r\n
0\r\n
\r\n
```


---

It is possible to add Tailer headers:
```
HTTP/1.1 200 OK
Transfer-Encoding: chunked
Trailer: X-Checksum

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
