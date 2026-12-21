# Jatayu Pulse v1.0.2

Maintenance update for JatayuOS 2.0 (Suvarna) and Debian 13.

- Read the operating system display name through Qt's system information API.
- Show consistent distribution information in the sidebar, System Information and About.
- Derive the About application version from the build version.
- Retain compatibility with Udaan, and avoid assigning a Debian base to unrelated distributions.
- Add automated OS identity regression tests for Suvarna, Udaan, other distributions, future Debian bases and missing metadata.

The existing read-only monitoring, layout, and launcher are unchanged.

Package: `jatayu-system-monitor_1.0.2-1_amd64.deb`. The Debian 13 GitHub Actions build runs five automated test targets and produces the package and SHA256SUMS. The stable release is published only on a version tag.

**Maintainer:** Anup Kumar Yadav <contact@jatayuos.in>
**Website:** https://jatayuos.in
**License:** GPL-3.0-or-later
