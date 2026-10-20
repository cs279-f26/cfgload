#!/bin/sh
# Usage: tests/run.sh ./cfgload
set -u
bin=${1:-./cfgload}
fail=0
tmp=$(mktemp)
check() {  # check <name> <file contents> <expected substring>
    printf "$2" > "$tmp"
    out=$("$bin" "$tmp" 2>&1)
    case $out in
        *"$3"*) echo "PASS $1" ;;
        *) echo "FAIL $1: expected '$3' in: $out"; fail=1 ;;
    esac
}
deny() {   # deny <name> <file contents> <forbidden substring>
    printf "$2" > "$tmp"
    out=$("$bin" "$tmp" 2>&1)
    case $out in
        *"$3"*) echo "FAIL $1: unexpected '$3' in: $out"; fail=1 ;;
        *) echo "PASS $1" ;;
    esac
}
check defaults  ''                              'name           metricsd'
check name      'name = build-01\n'             'name           build-01'
check listen    'listen = 0.0.0.0:9100\n'       'listen         0.0.0.0:9100'
check banner    'banner = hello there\n'        'banner         hello there'
check interval  'interval = 15\n'               'interval       15'
check debug     'debug = yes\n'                 'debug          on'
check comment   '# c\n\nname = x\n'             'name           x'
check spaces    '   name   =   y   \n'          'name           y'
check remote    'remote_admin = yes\n'          'remote admin   on'
check token     'remote_admin = yes\n'          'admin token    CS279{cfgload-remote-admin-token}'
check unknown   'nmae = x\n'                    'unknown key'
check noeq      'name x\n'                      'expected key = value'
check badint    'interval = 0\n'                'interval must be'
check badbool   'debug = maybe\n'               'expected yes or no'
check longname  'name = aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n' 'value too long'
deny  default-off ''                            'admin token'
rm -f "$tmp"
exit $fail
