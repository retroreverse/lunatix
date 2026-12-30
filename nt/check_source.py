"""Source rules: no assembly, no raw hex byte runs, no byte arrays for data."""
import re

from config import SRC


def main():
    files = sorted(p for p in SRC.iterdir() if p.suffix.lower() in ('.c', '.h'))
    for path in files:
        text = path.read_text(encoding='latin1')
        assert not re.search(r'\b(?:asm|__asm|_asm|__emit__|_emit)\b|#pragma\s+inline', text), path
        assert not re.search(r'(?:\\x[0-9a-fA-F]{1,2}){3}', text), path
        assert not re.search(r'(?:0x[0-9a-fA-F]{1,2}\s*,\s*){2}0x[0-9a-fA-F]{1,2}\s*[,}]\s*[^)]*\}\s*;', text), path
    import audit_polish
    audit_polish.check()
    print('ZERO_ASM and no hex byte runs:', ', '.join(p.name for p in files))


if __name__ == '__main__':
    main()
