# <date> <short cause>

## Summary

<One or two sentences. What failed, and what it was.>

## Host (from the log header)

| Field | Value |
| --- | --- |
| Build | `build: ...` line |
| System | `system: ...` line |
| GPU and driver | `vulkan: ...` line, or "not in the log" |

## Main error

<The first failure. Quote the log line exactly. Give its file and time in the log.>

```
<log line>
```

## Sequence of events

1. <First event>
2. <Second event>

## Cause

<The mechanism, or the hypotheses. Give a confidence: high, medium or low.>

## Later errors and their cause

| Error | Caused by |
| --- | --- |
| <error> | <the main error, or "itself"> |

## Files involved

| File | Function |
| --- | --- |
| <path> | <function> |

## Corrections

<None, or the commit that corrected the cause.>

## Tests

<What you ran. If you did not reproduce the failure, say so here and list what the log lacks.>

## Result

<Expected result and observed result.>

## Items that stay open

- <Item>
