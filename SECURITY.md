# Security

Please report vulnerabilities **privately** through
[GitHub security advisories](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/security/advisories/new),
not in public issues. We answer within a week.

Things worth knowing:

- The web interface uses HTTP basic authentication on your local network. Change the default
  password (`admin` / `pi-star`) on first use, and do not expose the hotspot to the internet.
- The setup network `MMDVM-Setup` has a default password: change it under *WiFi Config*.
- The USB console needs no password: physical access is the authorisation. It never prints
  secrets.
- Only the latest release receives fixes.
