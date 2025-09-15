const express = require("express");
const fileUpload = require("express-fileupload");
const { exec } = require("child_process");
const path = require("path");
const fs = require("fs");

const app = express();
const PORT = 3000;

// Serve static files (HTML/CSS)
app.use(express.static(path.join(__dirname, "public")));

// Ensure uploads and temp folders exist
const uploadsDir = path.join(__dirname, "uploads");
const tmpDir = path.join(__dirname, "tmp");
if (!fs.existsSync(uploadsDir)) fs.mkdirSync(uploadsDir);
if (!fs.existsSync(tmpDir)) fs.mkdirSync(tmpDir);

// Configure file upload for large files
app.use(fileUpload({
  limits: { fileSize: 50 * 1024 * 1024 }, // 50 MB
  useTempFiles: true,
  tempFileDir: tmpDir
}));

// Helper to run C++ executables
function runExecutable(exePath, inputFile, outputFile, callback) {
  exec(`"${exePath}" "${inputFile}" "${outputFile}"`, (error, stdout, stderr) => {
    if (error) return callback(stderr || error.message);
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
      if (err) return res.status(500).send("Compression failed: " + err);
      res.download(outputFile);
    });
  });
});

// Decompress route
app.post("/decompress", (req, res) => {
  if (!req.files || !req.files.file) return res.status(400).send("No file uploaded");

  const inputFile = path.join(uploadsDir, req.files.file.name);
  const outputFile = inputFile.replace("-compressed.bin", "-decompressed.txt");

  req.files.file.mv(inputFile, (err) => {
    if (err) return res.status(500).send(err);

    const decompressExe = path.join(__dirname, "cpp", "decompress.exe");
    runExecutable(decompressExe, inputFile, outputFile, (err) => {
      if (err) return res.status(500).send("Decompression failed: " + err);
      res.download(outputFile);
    });
  });
});

app.listen(PORT, () => console.log(`Server running at http://localhost:${PORT}`));
