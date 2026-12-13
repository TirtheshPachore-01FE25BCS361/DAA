# DAA Field Journal — Semester III

## Design direction
**Algorithm Field Journal** avoids the usual blue/purple gradient: warm paper, ink-black typography, a fine technical grid, and a distinctive accent colour per algorithm. The pages are built as editorial study sheets, not generic cards. The existing student profile image URL is reused from the earlier homepage.

## Files
- `index.html` — landing page and study index
- `master-theorem.html` — theory-only recurrence study
- `strassen.html`
- `combinatorics.html`
- `topological-sort.html`
- `skip-list.html`
- `boyer-moore.html`
- `tsp.html`
- `code/` — one standalone C++ file per study

Every topic page is self-contained: it includes its own HTML and CSS, with the full required sequence: problem definition, pseudocode, implementation, output, trace, test cases, time/space analysis, performance table/graph, comparison, conclusion, and references.

## Google Sites hand-off
Google Sites cannot host an arbitrary multi-page HTML folder directly. Use one of these two routes:

1. Publish this folder on GitHub Pages or Netlify, then add the published URL as a link/embed in the course Google Site.
2. Create one Google Sites subpage per topic, use the matching HTML as its design/content reference, and upload each matching `.cpp` file to Google Drive or GitHub. Set every code link to **Anyone with the link can view**.

Before submitting, open each topic link in a private/incognito browser window to confirm it does not request access.

