Lenient optional SP after status code
=====================================

### No space after status code (lenient)

<!-- meta={"type": "response-lenient-optional-sp-after-status"} -->
```http
HTTP/1.1 301


```

```log
off=0 message begin
off=0 len=4 span[protocol]="HTTP"
off=4 protocol complete
off=5 len=3 span[version]="1.1"
off=8 version complete
off=14 status complete
off=16 headers complete status=301 v=1/1 flags=0 content_length=0
```

### No space after status code with headers (lenient)

<!-- meta={"type": "response-lenient-optional-sp-after-status"} -->
```http
HTTP/1.1 204
Content-Length: 0


```

```log
off=0 message begin
off=0 len=4 span[protocol]="HTTP"
off=4 protocol complete
off=5 len=3 span[version]="1.1"
off=8 version complete
off=14 status complete
off=14 len=14 span[header_field]="Content-Length"
off=29 header_field complete
off=30 len=1 span[header_value]="0"
off=33 header_value complete
off=35 headers complete status=204 v=1/1 flags=20 content_length=0
off=35 message complete
```

### Space and reason after status code (lenient)

<!-- meta={"type": "response-lenient-optional-sp-after-status"} -->
```http
HTTP/1.1 301 Moved Permanently


```

```log
off=0 message begin
off=0 len=4 span[protocol]="HTTP"
off=4 protocol complete
off=5 len=3 span[version]="1.1"
off=8 version complete
off=13 len=17 span[status]="Moved Permanently"
off=32 status complete
off=34 headers complete status=301 v=1/1 flags=0 content_length=0
```

### Garbage after status code (lenient)

<!-- meta={"type": "response-lenient-optional-sp-after-status"} -->
```http
HTTP/1.1 301X


```

```log
off=0 message begin
off=0 len=4 span[protocol]="HTTP"
off=4 protocol complete
off=5 len=3 span[version]="1.1"
off=8 version complete
off=12 error code=13 reason="Invalid response status"
```

### Bare LF after status code (lenient, CR required)

<!-- meta={"type": "response-lenient-optional-sp-after-status"} -->
```http
HTTP/1.1 301\n\n
```

```log
off=0 message begin
off=0 len=4 span[protocol]="HTTP"
off=4 protocol complete
off=5 len=3 span[version]="1.1"
off=8 version complete
off=13 error code=25 reason="Missing expected CR after response line"
```

### Bare LF after status code (lenient all)

<!-- meta={"type": "response-lenient-all"} -->
```http
HTTP/1.1 301\n\n
```

```log
off=0 message begin
off=0 len=4 span[protocol]="HTTP"
off=4 protocol complete
off=5 len=3 span[version]="1.1"
off=8 version complete
off=13 status complete
off=14 headers complete status=301 v=1/1 flags=0 content_length=0
```

### Bare CR after status code (lenient all)

<!-- meta={"type": "response-lenient-all"} -->
```http
HTTP/1.1 301\rContent-Length: 0


```

```log
off=0 message begin
off=0 len=4 span[protocol]="HTTP"
off=4 protocol complete
off=5 len=3 span[version]="1.1"
off=8 version complete
off=13 status complete
off=13 len=14 span[header_field]="Content-Length"
off=28 header_field complete
off=29 len=1 span[header_value]="0"
off=32 header_value complete
off=34 headers complete status=301 v=1/1 flags=20 content_length=0
off=34 message complete
```
