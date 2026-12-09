[1mdiff --git a/content/docs/10-http-intro/01-http-1.1.md b/content/docs/10-http-intro/01-http-1.1.md[m
[1mindex 0212747..0b58079 100644[m
[1m--- a/content/docs/10-http-intro/01-http-1.1.md[m
[1m+++ b/content/docs/10-http-intro/01-http-1.1.md[m
[36m@@ -14,12 +14,18 @@[m [mdraft: false[m
 [m
 # Chunked[m
 [m
[32m+[m[32m## Basic[m
[32m+[m[32mRequest:[m
[32m+[m[32m```http[m
 ```[m
[31m-HTTP/1.1 200 OK[m
[31m-Date: Tue, 08 Dec 2026 03:00:00 GMT[m
[31m-Server: example-server[m
[31m-Transfer-Encoding: chunked[m
[31m-Content-Type: text/plain; charset=utf-8[m
[32m+[m
[32m+[m[32mResponse:[m
[32m+[m[32m```http[m
[32m+[m[32mHTTP/1.1 200 OK\r\n[m
[32m+[m[32mDate: Tue, 08 Dec 2026 03:00:00 GMT\r\n[m
[32m+[m[32mServer: example-server\r\n[m
[32m+[m[32mTransfer-Encoding: chunked\r\n[m
[32m+[m[32mContent-Type: text/plain; charset=utf-8\r\n[m
 \r\n[m
 <length in hex>\r\n[m
 <raw chunk data>\r\n[m
[36m@@ -30,7 +36,7 @@[m [mContent-Type: text/plain; charset=utf-8[m
 ```[m
 [m
 Body example:[m
[31m-```[m
[32m+[m[32m```text[m
 4\r\n[m
 Wiki\r\n[m
 5\r\n[m
[36m@@ -41,16 +47,16 @@[m [me\r\n[m
 \r\n[m
 ```[m
 Which the full data being transfered is:[m
[31m-```[m
[32m+[m[32m```text[m
 Wikipedia in[m
 [m
 chunks.[m
 ```[m
 [m
[31m----[m
[32m+[m[32m## Extension[m
 [m
[31m-The chunk may have optional **chunk extensions**:[m
[31m-```[m
[32m+[m[32mThe chunk may have optional chunk extension:[m
[32m+[m[32m```text[m
 4\r\n[m
 Wiki\r\n[m
 5;foo=bar\r\n[m
[36m@@ -61,15 +67,18 @@[m [me\r\n[m
 \r\n[m
 ```[m
 [m
[32m+[m[32m## Trailer[m
 [m
[31m----[m
[31m-[m
[31m-It is possible to add **Tailer** headers:[m
[32m+[m[32mIt is possible to add Trailer headers:[m
[32m+[m[32mRequest:[m
[32m+[m[32m```http[m
 ```[m
[31m-HTTP/1.1 200 OK[m
[31m-Transfer-Encoding: chunked[m
[31m-Trailer: X-Checksum[m
 [m
[32m+[m[32m```http[m
[32m+[m[32mHTTP/1.1 200 OK\r\n[m
[32m+[m[32mTransfer-Encoding: chunked\r\n[m
[32m+[m[32mTrailer: X-Checksum\r\n[m
[32m+[m[32m\r\n[m
 4\r\n[m
 Wiki\r\n[m
 5\r\n[m
[36m@@ -81,7 +90,7 @@[m [mX-Checksum: abc123\r\n[m
 \r\n[m
 ```[m
 [m
[31m----[m
[32m+[m[32m## Server Example[m
 [m
 {{% details title="The python code that serve the above examples" open=false %}}[m
 ```python[m
[36m@@ -185,3 +194,9 @@[m [mchunks.^M$[m
 ^M$[m
 ```[m
 {{% /details %}}[m
[32m+[m
[32m+[m[32m# Range[m
[32m+[m
[32m+[m[32m## Basic[m
[41m+[m
[41m+[m
