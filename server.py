from http.server import BaseHTTPRequestHandler, HTTPServer
import subprocess
import urllib.parse
import os


def render_page(content):

    return f"""
    <html>
    <head>

    <title>Attendance Manager</title>

    <style>

    body {{
        font-family: Arial;
        background:#f4f6f9;
    }}

    .container {{
        width:750px;
        margin:40px auto;
        background:white;
        padding:25px;
        border-radius:10px;
        box-shadow:0 0 12px rgba(0,0,0,0.1);
    }}

    h1,h2 {{
        text-align:center;
    }}

    .card {{
        border:1px solid #ddd;
        padding:15px;
        margin:15px 0;
        border-radius:8px;
        background:#fafafa;
    }}

    input {{
        width:100%;
        padding:8px;
        margin:6px 0;
    }}

    button {{
        padding:8px 15px;
        background:#007BFF;
        border:none;
        color:white;
        border-radius:5px;
        cursor:pointer;
    }}

    button:hover {{
        background:#0056b3;
    }}

    table {{
        width:100%;
        border-collapse:collapse;
        margin-top:20px;
    }}

    th {{
        background:#007BFF;
        color:white;
        padding:10px;
    }}

    td {{
        border:1px solid #ddd;
        padding:10px;
        text-align:center;
    }}

    tr:nth-child(even) {{
        background:#f2f2f2;
    }}

    .message {{
        padding:15px;
        background:#e9f5ff;
        border-left:5px solid #007BFF;
        margin-top:20px;
    }}

    .back {{
        margin-top:20px;
        text-align:center;
    }}

    a {{
        text-decoration:none;
        color:#007BFF;
        font-weight:bold;
    }}

    </style>

    </head>

    <body>

    <div class="container">

    {content}

    </div>

    </body>
    </html>
    """


class Handler(BaseHTTPRequestHandler):

    def do_GET(self):

        parsed = urllib.parse.urlparse(self.path)
        path = parsed.path
        query = urllib.parse.parse_qs(parsed.query)

        if path == "/":

            content = """

            <h1>Attendance Manager</h1>

            <div class="card">

            <h3>Add Student</h3>

            <form action="/add">
            RegNo
            <input name="reg">

            Name
            <input name="name">

            <button>Add Student</button>
            </form>

            </div>

            <div class="card">

            <h3>Remove Student</h3>

            <form action="/remove">
            RegNo
            <input name="reg">

            <button>Remove Student</button>
            </form>

            </div>

            <div class="card">

            <h3>Mark Attendance</h3>

            <form action="/mark">
            RegNo
            <input name="reg">

            Status (P/A)
            <input name="status">

            <button>Mark Attendance</button>
            </form>

            </div>

            <div class="card">

            <h3>Reports</h3>

            <a href="/display">Display Students</a><br><br>
            <a href="/attendance">Compute Attendance</a><br><br>
            <a href="/shortage">Shortage List</a><br><br>
            <a href="/summary">Class Summary</a>

            </div>

            """

            self.respond(render_page(content))

        elif path == "/add":

            reg = query.get("reg",[""])[0]
            name = query.get("name",[""])[0]

            output = subprocess.check_output(
                ["./attendance","add",reg,name],
                text=True
            )

            self.message_page(output)

        elif path == "/remove":

            reg = query.get("reg",[""])[0]

            output = subprocess.check_output(
                ["./attendance","remove",reg],
                text=True
            )

            self.message_page(output)

        elif path == "/mark":

            reg = query.get("reg",[""])[0]
            status = query.get("status",[""])[0]

            output = subprocess.check_output(
                ["./attendance","mark",reg,status],
                text=True
            )

            self.message_page(output)

        elif path == "/display":

            output = subprocess.check_output(
                ["./attendance","display"],
                text=True
            )

            lines = output.strip().split("\n")

            table = "<h2>Student Records</h2><table>"
            table += "<tr><th>RegNo</th><th>Name</th><th>Present</th><th>Total</th></tr>"

            for line in lines[1:]:

                parts = line.split()

                if len(parts) >= 4:

                    reg = parts[0]
                    present = parts[-2]
                    total = parts[-1]
                    name = " ".join(parts[1:-2])

                    table += f"""
                    <tr>
                    <td>{reg}</td>
                    <td>{name}</td>
                    <td>{present}</td>
                    <td>{total}</td>
                    </tr>
                    """

            table += "</table>"

            content = f"""
            {table}
            <div class="back"><a href="/">⬅ Back</a></div>
            """

            self.respond(render_page(content))


        elif path in ["/attendance","/shortage"]:

            cmd = path[1:]

            output = subprocess.check_output(
                ["./attendance",cmd],
                text=True
            )

            lines = output.strip().split("\n")

            table = "<h2>Attendance Report</h2><table>"
            table += "<tr><th>RegNo</th><th>Name</th><th>Attendance %</th></tr>"

            for line in lines[1:]:

                parts = line.split()

                if len(parts) >= 3:

                    reg = parts[0]
                    percent = parts[-1]
                    name = " ".join(parts[1:-1])

                    table += f"""
                    <tr>
                    <td>{reg}</td>
                    <td>{name}</td>
                    <td>{percent}</td>
                    </tr>
                    """

            table += "</table>"

            content = f"""
            {table}
            <div class="back"><a href="/">⬅ Back</a></div>
            """

            self.respond(render_page(content))


        elif path == "/summary":

            output = subprocess.check_output(
                ["./attendance","summary"],
                text=True
            )

            self.message_page(output)


    def message_page(self,msg):

        content=f"""
        <h2>Result</h2>

        <div class="message">
        {msg}
        </div>

        <div class="back">
        <a href="/">⬅ Back to Dashboard</a>
        </div>
        """

        self.respond(render_page(content))


    def respond(self,html):

        self.send_response(200)
        self.end_headers()
        self.wfile.write(html.encode())


PORT=int(os.environ.get("PORT",8000))

server=HTTPServer(("0.0.0.0",PORT),Handler)

print("Server running...")

server.serve_forever()