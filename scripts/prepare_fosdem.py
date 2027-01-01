# scripts/prepare_fosdem.py
import csv
import hashlib
import urllib.request
import xml.etree.ElementTree as ET
from pathlib import Path

URL = "https://fosdem.org/2026/schedule/xml"
RAW_PATH = Path("data/raw_fosdem2026_schedule.xml")
OUT_CSV = Path("data/app_fosdem2026.csv")

def hhmm_to_min(s: str) -> int:
    hh, mm = s.strip().split(":")
    return int(hh) * 60 + int(mm)

def main():
    RAW_PATH.parent.mkdir(parents=True, exist_ok=True)
    if not RAW_PATH.exists():
        print(f"Downloading {URL} ...")
        req = urllib.request.Request(URL, headers={"User-Agent": "HCMUTE-DSA-Project/1.0"})
        with urllib.request.urlopen(req, timeout=30) as resp:
            RAW_PATH.write_bytes(resp.read())

    sha256 = hashlib.sha256(RAW_PATH.read_bytes()).hexdigest()
    print(f"Raw XML SHA-256: {sha256}")

    root = ET.parse(RAW_PATH).getroot()
    rows = []

    # Use Day 1 across ALL rooms so intervals genuinely overlap (single livestream/attendee)
    day1 = root.find("day[@index='1']")
    if day1 is None:
        day1 = root.find("day")
    if day1 is None:
        raise RuntimeError("No <day> element found in schedule XML.")

    total_day_events = 0
    skipped_invalid_time = 0
    skipped_no_speaker = 0

    for room_el in day1.findall("room"):
        room_name = room_el.attrib.get("name", "unknown")
        for ev in room_el.findall("event"):
            total_day_events += 1
            ev_id = ev.attrib.get("id", "").strip()
            start_txt = (ev.findtext("start") or "").strip()
            dur_txt = (ev.findtext("duration") or "").strip()
            if not start_txt or not dur_txt:
                skipped_invalid_time += 1
                continue
            start_min = hhmm_to_min(start_txt)
            dur_min = hhmm_to_min(dur_txt)
            if dur_min <= 0:
                skipped_invalid_time += 1
                continue
            finish_min = start_min + dur_min
            title = " ".join((ev.findtext("title") or "").split())
            track = " ".join((ev.findtext("track") or "").split())
            persons_el = ev.find("persons")
            num_speakers = len(persons_el.findall("person")) if persons_el is not None else 0
            # Keep records with valid speaker count >= 1 (real talk/panel)
            if num_speakers <= 0:
                skipped_no_speaker += 1
                continue

            rows.append({
                "id": ev_id,
                "start": start_min,
                "finish": finish_min,
                "duration_min": dur_min,
                "num_speakers": num_speakers,
                "room": room_name,
                "track": track,
                "title": title,
            })

    rows.sort(key=lambda r: (r["finish"], r["start"], int(r["id"]) if r["id"].isdigit() else 0))

    with OUT_CSV.open("w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(
            f,
            fieldnames=["id", "start", "finish", "duration_min", "num_speakers", "room", "track", "title"],
        )
        writer.writeheader()
        writer.writerows(rows)

    print(
        f"Day-1 raw events={total_day_events} | skipped_invalid_time={skipped_invalid_time} "
        f"| skipped_no_speaker={skipped_no_speaker} | kept={len(rows)}"
    )
    print(f"Wrote {len(rows)} real overlapping Day-1 events to {OUT_CSV}")
    if len(rows) < 100:
        raise RuntimeError(f"Expected >= 100 records, got {len(rows)}")

if __name__ == "__main__":
    main()
