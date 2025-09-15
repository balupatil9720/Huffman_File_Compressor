const express = require("express");
const fileUpload = require("express-fileupload");
const { exec } = require("child_process");
const path = require("path");
const fs = require("fs");

const app = express();
const PORT = 3000;

// Enable file uploads
app.use(fileUpload());

// Serve static files (HTML/CSS/JS)
app.use(express.static(path.join(__dirname, "public")));

// Ensure uploads folder exists
const uploadsDir = path.join(__dirname, "uploads");
if (!fs.existsSync(uploadsDir)) fs.mkdirSync(uploadsDir);

// Helper to run executables
function runExecutable(exePath, inputFile, outputFile, callback) {
  exec(`"${exePath}" "${inputFile}" "${outputFile}"`, (error, stdout, stderr) => {
    if (error) {
      console.error("Execution error:", stderr);
      return callback(stderr);
    }
    console.log(stdout);
    callback(null);
  });
}

// Compress route
app.post("/compress", (req, res) => {
  if (!req.files || !req.files.file) return res.status(400).send("No file uploaded");

  const inputFile = path.join(uploadsDir, req.files.file.name);
  const outputFile = inputFile + "-compressed.bin";

  req.files.file.mv(inputFile, (err) => {
    if (err) return res.status(500).send(err);

    const compressExe = path.join(__dirname, "cpp", "compress.exe");
    runExecutable(compressExe, inputFile, outputFile, (err) => {
      if (err) return res.status(500).send(err);
      if (!fs.existsSync(outputFile)) return res.status(500).send("Compression failed!");
      res.download(outputFile);
    });
  });
});

// Decompress route
app.post("/decompress", (req, res) => {
  if (!req.files || !req.files.file) return res.status(400).send("No file uploaded");

  const inputFile = path.join(uploadsDir, req.files.file.name);
  const outputFile = inputFile.replace(/-compressed\.bin$/, "") + "-decompressed.txt";

  req.files.file.mv(inputFile, (err) => {
    if (err) return res.status(500).send(err);

    const decompressExe = path.join(__dirname, "cpp", "decompress.exe");
    runExecutable(decompressExe, inputFile, outputFile, (err) => {
      if (err) return res.status(500).send(err);
      if (!fs.existsSync(outputFile)) return res.status(500).send("Decompression failed!");
      res.download(outputFile);
    });
  });
});

app.listen(PORT, () => console.log(`Server running at http://localhost:${PORT}`));
