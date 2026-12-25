"""objective_layout.py - where the objectives stand on the three pages that list them, offline (25.12): pause menu, result page, briefing.

The boxes are read from the interface files of a stage (after objective_stage.py), the lines are those of layout.py, the arithmetic is that of
  src/x64/clean/own/menu/objective_rows.h                          pause menu, result page (tests/objective_rows holds the two against each other)
  MainMenu_BuildObjectiveRows (own/generated_shared_hud/xhud5684d0l_01.cpp), gapBelow (src/game/ui/gui/map_minimap/main_menu.h)      briefing
Used by text_checks.py K14 for every mission, five languages. Pixels of the 960 x 720 frame, y downwards.

Screen shapes: the menus are always laid out in this 960 x 720 frame. 4:3 shows it as it is, 16:10 and 16:9 the same height with more at both sides
(WideScreenAlign moves a column by 136 px, box and text together), so a text breaks at the same place on all of them. 21:9 shows the game's menus
cut off above and below (y 86..634), as it always did: the frame of the pause menu begins above the picture there. That is no matter of the texts.
"""
import os, re
import layout

PICTURE, WIDTH = 720.0, 960.0
FONT, FONT_BRIEF, FONT_HEAD = 'Arial15', 'Arial16', 'Viper19'              # pause menu, result page and hint; rows of the briefing; headings
# objective_rows.h
BETWEEN_ROWS, FOOT, TITLE_TOP, FRAME_TOP_LEAST = 2.0, 6.0, 154.0, 12.0
ROW, FRAME_PAD, PAGE_TOP, GAP_LEAST = 20.0, 10.0, 125.0, 4.0
PAGE_HIGH = 470.0                                                          # RewardsScreen_Enter: 0.65277779, what headings, frames and gaps share
HEAD_CLEAR = 146.0                                                         # the title of the briefing ends here (fe_frame_title.lua, title.tga)
BOTTOM_FRAME = 590.0                                                       # the lower frame of the menus begins here (fe_frame.lua, frame_topbottom.tga)
MAP_LEFT = 610.0                                                           # the marks on the map of the briefing begin about here
GLYPH_FOOT = 3.0                                                           # the empty foot of a line may hang out of its box


# ---------------------------------------------------------------- boxes
def block(text, *names):
    """the body of ["a"] = { .. ["b"] = { .. } }, comments out"""
    t = re.sub(r'--[^\n]*', '', text)
    for n in names:
        m = re.search(r'\[\s*"%s"\s*\]\s*=\s*\{' % re.escape(n), t)
        if not m:
            raise ValueError('no widget %s' % ' / '.join(names))
        depth, i = 1, m.end()
        while depth and i < len(t):
            depth += (t[i] == '{') - (t[i] == '}')
            i += 1
        t = t[m.end():i - 1]
    return t


def prop(body, name, default=None):
    """numbers of a property of the widget itself, not of its children: { 0.284375+0.020833, 0.5 } -> [..]; a word or string as it stands"""
    own, depth = [], 0
    for part in re.split(r'([{}])', body):
        if part == '{':
            depth += 1
        own.append(part if depth <= 1 else '')
        if part == '}':
            depth -= 1
    m = re.search(r'\[\s*"%s"\s*\]\s*=\s*(\{[^{}]*\}|"[^"]*"|[^,\n]+)' % name, ''.join(own))
    if not m:
        return default
    v = m[1].strip()
    if v.startswith('{'):
        return [eval(x, {'__builtins__': {}}) for x in v[1:-1].split(',') if re.fullmatch(r'[\s\d.eE+\-*/()]+', x) and x.strip()]
    return v.strip('"')


def corner(body):
    """upper left corner in its parent, pixels"""
    x, y = prop(body, 'Pos')[:2]
    pivot, size = prop(body, 'Pivot', [0, 0]), prop(body, 'Size', [0, 0])
    return (x - pivot[0] * size[0]) * WIDTH, (y - pivot[1] * size[1]) * PICTURE


def size(body):
    w, h = prop(body, 'Size')[:2]
    return w * WIDTH, h * PICTURE


class Boxes:
    """the numbers the three pages are made of; read(rel) gives the text of an interface file"""
    def __init__(self, read):
        p = read('interface/gui_pause_objectives.lua')
        f = block(p, 'GUI_pause_objectives_FrameBox')
        one, two = block(p, 'GUI_pause_objectives_FrameBox', 'Primary_Listbox'), block(p, 'GUI_pause_objectives_FrameBox', 'Secondary_Listbox')
        self.pause_top, self.pause_high = corner(f)[1], size(f)[1]
        self.pause_lists = corner(one)[1]
        self.pause_room = {'primary': size(one)[0], 'secondary': size(two)[0]}
        s = read('interface/fe_scoring.lua')
        text, word = block(s, 'obj_template_Group', 'primary_Text'), block(s, 'obj_template_Group', 'primary_value_Text')
        self.score_room, self.score_breaks = size(text)[0], prop(text, 'Multiline', 'true') == 'true'
        self.score_left = corner(text)[0]
        self.score_word_right = corner(word)[0] + size(word)[0]
        head, frame = block(s, 'primary_header_Text'), block(s, 'primary_FrameBox')
        self.score_head = corner(frame)[1] - corner(head)[1]              # from the heading to its frame
        b = read('interface/fe_briefing.lua')
        group = block(b, 'New_Group')
        x0, y0 = corner(group)
        up, mid, low = (block(b, 'New_Group', n) for n in ('Primary_Text', 'dest_Text', 'dest_2_Text'))
        self.brief_head = y0 + (corner(up)[1] if prop(up, 'Pos') else 0)
        self.brief_first = y0 + corner(mid)[1]
        self.brief_second = y0 + corner(low)[1]
        self.brief_left, self.brief_room = x0 + corner(mid)[0], size(mid)[0]
        self.brief_maker = prop(mid, 'DefaultText')                        # its height is taken off the distance between two rows
        h = read('interface/fe_helpline.lua')
        try:
            hint = block(h, 'objective_helpline_Text')
        except ValueError:
            hint = block(h, 'content_helpline_Text')                       # without the layer objrows
        self.hint_left, self.hint_top = corner(hint)
        self.hint_room = size(hint)[0]
        self.hint_bottom = self.hint_top + size(hint)[1]


# ---------------------------------------------------------------- lines and heights
def count(font, t, room):
    return len(layout.lines(font, t, room))


def high(font, n):
    return ((n - 1) * 0.85 + 1) * font.height


def is_cut(font, t, room):
    """a word wider than the box is cut in the middle"""
    return any(font.width(w) > room for w in re.split(r'[\s\u200b]+', font.prepare(t)) if w and not any(layout.is_cjk(ord(ch)) for ch in w))


# ---------------------------------------------------------------- objective_rows.h again
def pause_frame(primary, secondary, line, top, height, lists):
    """heights of the texts -> (changes, top, height)"""
    if not any(h > line * 1.5 for h in list(primary) + list(secondary)):
        return False, top, height
    needed = max(height, lists + max(sum(h + BETWEEN_ROWS for h in rows) for rows in (primary, secondary)) + FOOT)
    if top + needed > TITLE_TOP:
        top = max(min(top, FRAME_TOP_LEAST), TITLE_TOP - needed)
    return True, top, needed


def score_row(text, line):
    return ROW + max(0.0, text - line)


def score_gap(gap, more, groups):
    return max(min(gap, GAP_LEAST), gap - more / (groups + 1))


def score_page(groups, line, head):
    """[[heights of the texts of a group]] -> (gap the game left, gap now, y where the last frame ends)"""
    rows = sum(map(len, groups))
    gap = (PAGE_HIGH - rows * ROW - (ROW + head) * len(groups)) / (len(groups) + 1)
    more = sum(score_row(h, line) - ROW for g in groups for h in g)
    now = score_gap(gap, more, len(groups)) if more > 0 else gap
    y = PAGE_TOP + now
    for g in groups:
        y += head + FRAME_PAD + sum(score_row(h, line) for h in g) + FRAME_PAD + now
    return gap, now, y - now


def briefing_end(groups, font, head_font, box):
    """{kind: [heights of the rows]} -> y where the column ends"""
    upper = box.brief_first - box.brief_head - head_font.height
    lower = box.brief_second - box.brief_first - high(font, count(font, box.brief_maker, box.brief_room))
    y = end = box.brief_first
    for kind in ('primary', 'secondary', 'hidden'):
        if kind != 'primary':
            y += upper + head_font.height + upper
            end = y - upper
        for h in groups.get(kind, ()):
            end = y + h
            y += h + lower
    return end
