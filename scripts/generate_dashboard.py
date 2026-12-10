
import json
from pathlib import Path
from datetime import datetime, timedelta, timezone

ROOT = Path(__file__).resolve().parents[1]
stats = json.loads((ROOT / "stats.json").read_text(encoding="utf-8"))

IST = timezone(timedelta(hours=5, minutes=30))
today = datetime.now(IST).date()

total = stats.get("totalSolved", 0)
streak = stats.get("currentStreak", 0)
best = stats.get("maxStreak", 0)
activity = stats.get("activityHistory", {})
today_count = activity.get(today.isoformat(), 0)
counts = stats.get("difficultyCounts", {})

if stats.get("lastSyncDate") not in [
    today.isoformat(),
    (today - timedelta(days=1)).isoformat()
]:
    streak = 0

svg = [
    '<svg xmlns="http://www.w3.org/2000/svg" width="850" height="510" viewBox="0 0 850 510">',
    '<rect width="850" height="510" rx="20" fill="#0D1117"/>',
    '<rect x="1" y="1" width="848" height="508" rx="20" fill="none" stroke="#FF4500"/>'
]

def text(x, y, value, size=16, color="#C9D1D9"):
    svg.append(
        f'<text x="{x}" y="{y}" '
        f'font-family="Arial,sans-serif" '
        f'font-size="{size}" fill="{color}">{value}</text>'
    )

def rect(x, y, w, h, color, radius=5):
    svg.append(
        f'<rect x="{x}" y="{y}" width="{w}" '
        f'height="{h}" rx="{radius}" fill="{color}"/>'
    )

# Dashboard header
text(30, 40, "DSA ANALYTICS", 28, "#FF6437")
text(30, 63, "ABHI-H06 / PERFORMANCE TRACKER", 13)

# Statistics cards
cards = [
    ("TOTAL SOLVED", total),
    ("CURRENT STREAK", streak),
    ("BEST STREAK", best),
    ("SOLVED TODAY", today_count)
]

for i, (label, value) in enumerate(cards):
    x = 30 + i * 200
    rect(x, 85, 190, 85, "#161B22", 10)
    rect(x, 85, 190, 3, "#FF4500", 1)
    text(x + 12, 108, label, 12)
    text(x + 12, 150, value, 32, "#FF6437")

# Difficulty analytics
text(30, 205, "DIFFICULTY DISTRIBUTION", 16)

levels = [
    ("Easy", "#22C55E"),
    ("Medium", "#F59E0B"),
    ("Hard", "#EF4444"),
    ("Basic", "#94A3B8")
]

for i, (label, color) in enumerate(levels):
    count = counts.get(label.lower(), 0)
    y = 225 + i * 30

    text(30, y + 13, label, 14, color)
    rect(130, y, 620, 12, "#21262D")

    if count:
        width = 620 * min(count / max(total, 1), 1)
        rect(130, y, width, 12, color)

    text(775, y + 12, count, 14)

# Coding activity heatmap
text(30, 365, "CODING ACTIVITY / LAST 182 DAYS", 16)

colors = [
    "#21262D",
    "#612519",
    "#9B3020",
    "#D84620",
    "#FF6437"
]

for i in range(182):
    day = today - timedelta(days=181 - i)
    count = activity.get(day.isoformat(), 0)

    x = 30 + (i // 7) * 30
    y = 378 + (i % 7) * 12

    rect(x, y, 24, 9, colors[min(count, 4)], 2)

# Heatmap legend
text(630, 479, "Less", 11)

for i, color in enumerate(colors):
    rect(665 + i * 18, 469, 13, 13, color, 2)

text(760, 479, "More", 11)

# Footer
text(
    30, 497,
    "AUTOMATED WITH PYTHON AND GITHUB ACTIONS",
    10
)

svg.append("</svg>")

(ROOT / "dashboard.svg").write_text(
    "\n".join(svg),
    encoding="utf-8"
)

print("DSA dashboard generated successfully!")
