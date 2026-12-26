# Usage (in the repository): clean_outputs.py : replaces paths, user and node names in outputs/ by placeholders
import glob, re
for f in glob.glob('outputs/**/r.*', recursive=True):
    s = open(f, errors='replace').read()
    s = re.sub(r'(PROGRAM (?:STARTED|RAN|STOPPED|ENDED) ON\s+)\S+', r'\1<node>', s)
    s = re.sub(r'(PROGRAM (?:STARTED|RAN|STOPPED|ENDED) BY\s+)\S+', r'\1<user>', s)
    s = re.sub(r'(PROGRAM (?:STARTED|RAN|STOPPED|ENDED) IN )[^\n]*(?:\n {40,}\S+)?', r'\1<path>', s)
    s = re.sub(r'(CP2K\| (?:Program compiled in|Data directory path|Program compiled on|Input file name)\s+)[^\n]*(?:\nCP2K\| {10,}\S+)*', r'\1<path>', s)
    s = re.sub(r'/(?:scratch|pc2|tmp|opt/software)/[^\s*]*', '<path>', s)
    s = re.sub(r'(host |node |\[)login\d+', r'\1<node>', s)
    open(f, 'w').write(s)
