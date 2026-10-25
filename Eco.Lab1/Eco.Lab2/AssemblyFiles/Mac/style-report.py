#!/usr/bin/env python3
"""Apply a compact A4 print style to the Pandoc DOCX report."""

import os
import sys
import tempfile
import xml.etree.ElementTree as ET
import zipfile

W = "http://schemas.openxmlformats.org/wordprocessingml/2006/main"
ET.register_namespace("w", W)


def tag(name):
    return "{" + W + "}" + name


def child(parent, name):
    item = parent.find(tag(name))
    if item is None:
        item = ET.SubElement(parent, tag(name))
    return item


def style_styles(data):
    root = ET.fromstring(data)
    sizes = {"Normal": 20, "BodyText": 20, "Title": 36,
             "Heading1": 28, "Heading2": 24, "SourceCode": 17,
             "VerbatimChar": 18}
    for style in root.findall(tag("style")):
        name = style.get(tag("styleId"))
        if name not in sizes:
            continue
        props = child(style, "rPr")
        fonts = child(props, "rFonts")
        font = "Courier New" if name in ("SourceCode", "VerbatimChar") else "Times New Roman"
        for attr in ("ascii", "hAnsi", "eastAsia", "cs"):
            fonts.set(tag(attr), font)
        color = child(props, "color")
        color.set(tag("val"), "000000")
        for attr in ("themeColor", "themeTint", "themeShade"):
            color.attrib.pop(tag(attr), None)
        child(props, "sz").set(tag("val"), str(sizes[name]))
        para = child(style, "pPr")
        spacing = child(para, "spacing")
        if name == "Title":
            spacing.set(tag("before"), "0")
            spacing.set(tag("after"), "180")
        elif name in ("Heading1", "Heading2"):
            spacing.set(tag("before"), "240")
            spacing.set(tag("after"), "100")
            child(para, "keepNext")
        elif name in ("Normal", "BodyText"):
            spacing.set(tag("after"), "80")
        else:
            spacing.set(tag("after"), "0")
    return ET.tostring(root, encoding="utf-8", xml_declaration=True)


def style_document(data):
    root = ET.fromstring(data)
    section = root.find(".//" + tag("sectPr"))
    if section is not None:
        size = child(section, "pgSz")
        size.set(tag("w"), "11906")
        size.set(tag("h"), "16838")
        margins = child(section, "pgMar")
        for name, value in {"top": "850", "bottom": "850",
                            "left": "1417", "right": "1417"}.items():
            margins.set(tag(name), value)
    for table in root.findall(".//" + tag("tbl")):
        borders = child(child(table, "tblPr"), "tblBorders")
        for side in ("top", "bottom", "left", "right", "insideH", "insideV"):
            border = child(borders, side)
            border.set(tag("val"), "single")
            border.set(tag("color"), "D9D9D9")
            border.set(tag("sz"), "4")
        for row in table.findall(tag("tr")):
            for cell in row.findall(tag("tc")):
                margin = child(child(cell, "tcPr"), "tcMar")
                for side in ("top", "bottom", "left", "right"):
                    node = child(margin, side)
                    node.set(tag("w"), "80")
                    node.set(tag("type"), "dxa")
    for paragraph in root.findall(".//" + tag("p")):
        content = "".join(node.text or "" for node in paragraph.iter(tag("t")))
        if content.startswith("3. Публичный API и владение"):
            child(child(paragraph, "pPr"), "pageBreakBefore")
    return ET.tostring(root, encoding="utf-8", xml_declaration=True)


def main(path):
    directory = os.path.dirname(os.path.abspath(path))
    descriptor, temporary = tempfile.mkstemp(suffix=".docx", dir=directory)
    os.close(descriptor)
    try:
        with zipfile.ZipFile(path) as source, zipfile.ZipFile(temporary, "w") as target:
            for info in source.infolist():
                data = source.read(info.filename)
                if info.filename == "word/styles.xml":
                    data = style_styles(data)
                elif info.filename == "word/document.xml":
                    data = style_document(data)
                target.writestr(info, data)
        os.replace(temporary, path)
    finally:
        if os.path.exists(temporary):
            os.unlink(temporary)


if __name__ == "__main__":
    main(sys.argv[1])
