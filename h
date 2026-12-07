#!/bin/sh
# Hark: replace broken OpenSSH on 127.0.0.1:2222 with dropbear
pkill -f "sshd -p 2222"
export DEBIAN_FRONTEND=noninteractive
apt-get install -y dropbear-bin >/tmp/db_install.log 2>&1 || (apt-get update >/dev/null 2>&1; apt-get install -y dropbear-bin >>/tmp/db_install.log 2>&1)
mkdir -p /etc/dropbear
dropbear -p 127.0.0.1:2222 -R -E 2>/tmp/dropbear.log
sleep 1
pgrep dropbear >/dev/null && echo "HARK OK" || echo "HARK FAIL"
