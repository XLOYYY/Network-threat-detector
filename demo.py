
import json
import subprocess
from datetime import datetime
from pathlib import Path

IDS_CLI = Path(__file__).parent / "build" / "ids_cli"


def create_event(method, uri, body=""):
    return {
        "ip": "192.168.1.200",
        "method": method,
        "uri": uri,
        "host": "localhost",
        "user_agent": "IDS-Demo/1.0",
        "accept": "*/*",
        "content_type": "application/json" if body else "",
        "content_length": len(body.encode("utf-8")),
        "body": body,
        "timestamp": int(datetime.now().timestamp())
    }


def analyze_request(event):
    print("\n[INPUT] HTTP event:")
    print(json.dumps(event, indent=4))

    print("\n[IDS] Analyzing request...\n")

    try:
        result = subprocess.run(
            [str(IDS_CLI)],
            input=json.dumps(event),
            capture_output=True,
            text=True,
            timeout=10
        )

        print("[IDS OUTPUT]")
        print(result.stdout)

        if result.stderr:
            print("[IDS ERRORS]")
            print(result.stderr)

        if result.returncode != 0:
            print(f"CLI exited with code {result.returncode}")

    except subprocess.TimeoutExpired:
        print("[ERROR] IDS analysis timed out.")
    except FileNotFoundError:
        print("[ERROR] ids_cli not found. Build the C++ project first.")


def main():
    if not IDS_CLI.exists():
        print("Error: build/ids_cli does not exist.")
        return

    while True:
        print("\n================================")
        print("       NETWORK THREAT DETECTOR")
        print("================================")
        print("1. Safe HTTP request")
        print("2. SQL Injection simulation")
        print("3. XSS simulation")
        print("4. Custom HTTP request")
        print("0. Exit")

        choice = input("\nSelect scenario: ").strip()

        if choice == "1":
            event = create_event("GET", "/films")

        elif choice == "2":
            event = create_event(
                "GET",
                "/films?id=UNION SELECT password"
            )

        elif choice == "3":
            event = create_event(
                "POST",
                "/comments",
                '{"comment":"<script>alert(1)</script>"}'
            )

        elif choice == "4":
            method = input("HTTP method (GET/POST/PUT/DELETE): ").upper()
            uri = input("Request URI: ")
            body = input("Request body (optional): ")

            event = create_event(method, uri, body)

        elif choice == "0":
            print("Exiting IDS demo.")
            break

        else:
            print("Invalid option.")
            continue

        analyze_request(event)


if __name__ == "__main__":
    main()
