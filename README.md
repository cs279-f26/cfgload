# cfgload

Reads and checks the configuration of `metricsd`, our metrics collector, and
prints the effective settings. The daemon calls it at start-up; operators run
it by hand to check a file before deploying it.

```
$ cat metricsd.conf
# the collector on the build host
name    = build-01
listen  = 127.0.0.1:9100
banner  = metricsd on build-01
interval = 15
debug   = no

$ ./cfgload metricsd.conf
name           build-01
listen         127.0.0.1:9100
banner         metricsd on build-01
interval       15
debug          off
remote admin   off
```

## The file format

One `key = value` per line; blank lines and lines starting with `#` are
skipped. Leading and trailing blanks are trimmed. Lines are at most 255
characters. Unknown keys are an error, so a typo cannot silently disable a
setting.

| Key | Meaning | Limit |
|---|---|---|
| `name` | the instance name | 31 characters |
| `listen` | the listen address | 31 characters |
| `banner` | the greeting sent to clients | 47 characters |
| `interval` | the scrape interval, in seconds | 1 to 3600 |
| `debug` | verbose logging | `yes` or `no` |
| `remote_admin` | allow the admin interface from the network | `yes` or `no` |

`remote_admin` is off unless the file sets it: it exposes the admin
interface, so deployments set it only on the isolated management network.

## Building

`make` builds `./cfgload`; `make test` runs the tests. `make fuzz CC=clang`
builds a libFuzzer harness for the parser.
