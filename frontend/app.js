
const examples = {
    safe: {
        ip: "192.168.1.100",
        method: "GET",
        uri: "/films",
        host: "localhost",
        userAgent: "Mozilla/5.0",
        contentType: "",
        body: ""
    },
    sqli: {
        ip: "192.168.1.105",
        method: "GET",
        uri: "/login?id=UNION SELECT password",
        host: "localhost",
        userAgent: "Demo",
        contentType: "",
        body: ""
    },
    xss: {
        ip: "192.168.1.110",
        method: "POST",
        uri: "/comment",
        host: "localhost",
        userAgent: "Demo",
        contentType: "application/x-www-form-urlencoded",
        body: "comment=<script>alert(1)</script>"
    },
    custom: {
        ip: "192.168.1.200",
        method: "GET",
        uri: "/",
        host: "localhost",
        userAgent: "IDS-Dashboard",
        contentType: "",
        body: ""
    }
};

function loadExample(name) {
    const data = examples[name];

    document.getElementById("ip").value = data.ip;
    document.getElementById("method").value = data.method;
    document.getElementById("uri").value = data.uri;
    document.getElementById("host").value = data.host;
    document.getElementById("userAgent").value = data.userAgent;
    document.getElementById("contentType").value = data.contentType;
    document.getElementById("body").value = data.body;

    document.getElementById("result").className = "result hidden";
}

async function analyzeRequest() {
    const button = document.getElementById("analyzeBtn");
    const resultBox = document.getElementById("result");

    const body = document.getElementById("body").value;

    const payload = {
        ip: document.getElementById("ip").value.trim(),
        method: document.getElementById("method").value,
        uri: document.getElementById("uri").value,
        host: document.getElementById("host").value,
        user_agent: document.getElementById("userAgent").value,
        accept: "*/*",
        content_type: document.getElementById("contentType").value,
        content_length: new TextEncoder().encode(body).length,
        body: body
    };

    if (!payload.ip || !payload.uri) {
        alert("IP address and URI are required.");
        return;
    }

    button.disabled = true;
    button.textContent = "Analyzing...";
    resultBox.className = "result hidden";

    try {
        const response = await fetch("/api/analyze", {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify(payload)
        });

        const data = await response.json();

        if (!response.ok) {
            throw new Error(data.detail || "Analysis failed");
        }

        const detected = data.status === "threat";

        resultBox.className = detected ? "result threat" : "result safe";

        resultBox.innerHTML = `
            <h3>${detected ? "⚠ Threat detected" : "✓ No threats detected"}</h3>
            <p>
                Status: <strong>${detected ? "THREAT" : "SAFE"}</strong><br>
                Source IP: <strong>${escapeHTML(data.ip)}</strong>
            </p>
            <pre>${escapeHTML(data.output || "")}</pre>
            ${data.error ? `<pre>${escapeHTML(data.error)}</pre>` : ""}
        `;

        if (detected) {
            await loadIncidents();
        }
    } catch (error) {
        resultBox.className = "result threat";
        resultBox.innerHTML = `
            <h3>Analysis error</h3>
            <p>${escapeHTML(error.message)}</p>
        `;
    } finally {
        button.disabled = false;
        button.textContent = "Run analysis →";
    }
}

async function loadIncidents() {
    const rows = document.getElementById("incidentRows");

    try {
        const response = await fetch("/api/incidents/");

        if (!response.ok) {
            throw new Error("Could not load incidents");
        }

        const incidents = await response.json();

        document.getElementById("totalIncidents").textContent =
            incidents.length;

        document.getElementById("highIncidents").textContent =
            incidents.filter(i => i.severity.toLowerCase() === "high").length;

        if (incidents.length === 0) {
            rows.innerHTML = `
                <tr><td colspan="5" class="empty">No incidents recorded.</td></tr>
            `;
            return;
        }

        rows.innerHTML = incidents.map(incident => {
            const severity = escapeHTML(incident.severity);
            const threats = incident.threats || [];

            return `
                <tr>
                    <td>#${incident.id}</td>
                    <td>${escapeHTML(incident.source_ip)}</td>
                    <td>${formatTimestamp(incident.timestamp)}</td>
                    <td>
                        <span class="severity ${severity.toLowerCase()}">
                            ${severity.toUpperCase()}
                        </span>
                    </td>
                    <td>${threats.length}</td>
                </tr>
            `;
        }).join("");

    } catch (error) {
        rows.innerHTML = `
            <tr><td colspan="5" class="empty">${escapeHTML(error.message)}</td></tr>
        `;
    }
}

function formatTimestamp(timestamp) {
    return new Date(timestamp * 1000).toLocaleString();
}

function escapeHTML(value) {
    return String(value).replace(/[&<>"']/g, char => ({
        "&": "&amp;",
        "<": "&lt;",
        ">": "&gt;",
        '"': "&quot;",
        "'": "&#039;"
    })[char]);
}

loadIncidents();
loadExample("safe");
