"""Cache busting for our own CSS and JS.

The bucket serves assets/* with max-age=86400, so after a site update a phone could keep a day-old
extra.css next to the new HTML and show the page half styled. Every reference to a file in
assets/css or assets/js gets ?v=<content hash>, so a new file means a new URL.
"""
import hashlib
import pathlib
import re

REF = re.compile(r'((?:\.\./)*assets/(?:css|js)/[\w.-]+\.(?:css|js))(?=["\'])')


def on_post_build(config, **kwargs):
    site = pathlib.Path(config["site_dir"])
    hashes = {}
    for f in list((site / "assets" / "css").glob("*.css")) + list((site / "assets" / "js").glob("*.js")):
        hashes[f.relative_to(site).as_posix()] = hashlib.sha256(f.read_bytes()).hexdigest()[:10]

    def add(m):
        path = m.group(1)
        h = hashes.get(re.sub(r"^(?:\.\./)+", "", path))
        return f"{path}?v={h}" if h else path

    for html in site.rglob("*.html"):
        text = html.read_text(encoding="utf-8")
        new = REF.sub(add, text)
        if new != text:
            html.write_text(new, encoding="utf-8")
