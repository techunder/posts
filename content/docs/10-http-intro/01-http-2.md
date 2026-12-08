---
title: "HTTP 2"
weight: 2
bookCollapseSection: false
draft: false
---
<!-- Copyright © 2026 Techunder (Guanhua Liu) | All Rights Reserved | https://techunder.tech | Email: techunder@163.com -->
<div class="page-title">HTTP 2</div>
<div class="page-info">
   <span class="organized-tag">整理</span>
  发布时间：2026-12-08 | 更新时间：2026-12-08
</div>
{{< katex />}}

# Chunked

```
:status: 200
content-type: video/x-flv
access-control-allow-origin: *
```

No `Transfer-Encoding` header, no `Content-Length` header.

1. HEADERS frame
2. DATA frame
3. DATA frame
4. ...
5. DATA frame + END_STREAM flag

