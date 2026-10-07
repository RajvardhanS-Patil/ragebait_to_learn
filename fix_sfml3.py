import os
import re

def process_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()

    # Generic SFML 3 fixes
    content = re.sub(r'setPosition\(([^,]+),\s*([^)]+)\)', r'setPosition({\1, \2})', content)
    content = re.sub(r'setOrigin\(([^,]+),\s*([^)]+)\)', r'setOrigin({\1, \2})', content)
    content = re.sub(r'sf::Uint8', r'uint8_t', content)
    content = re.sub(r'sf::Int16', r'int16_t', content)
    content = re.sub(r'sf::LineStrip', r'sf::PrimitiveType::LineStrip', content)
    content = re.sub(r'sf::Keyboard::(Left|Right|A|D|Space|Up|W|R|M|T|Return)', r'sf::Keyboard::Key::\1', content)
    content = re.sub(r'bounds\.width', r'bounds.size.x', content)
    content = re.sub(r'bounds\.height', r'bounds.size.y', content)
    content = content.replace('font.loadFromFile', 'font.openFromFile')

    # VideoMode
    content = content.replace('sf::VideoMode(WINDOW_W, WINDOW_H)', 'sf::VideoMode({WINDOW_W, WINDOW_H})')

    with open(filepath, 'w') as f:
        f.write(content)

for root, _, files in os.walk('.'):
    for file in files:
        if file.endswith('.cpp') or file.endswith('.hpp'):
            process_file(os.path.join(root, file))
