from flask import Flask, render_template
from scanner import scan_wifi, detect_evil_twin

app = Flask(__name__)

@app.route("/")
def home():
    networks = scan_wifi()
    suspicious = detect_evil_twin(networks)

    return render_template(
        "index.html",
        networks=networks,
        suspicious=suspicious
    )

if __name__ == "__main__":
    app.run(debug=True)
