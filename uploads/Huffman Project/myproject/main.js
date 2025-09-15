async function uploadFile(form, url) {
  const formData = new FormData(form);
  const response = await fetch(url, {
    method: "POST",
    body: formData
  });

  if (response.ok) {
    const blob = await response.blob();
    const filename = response.headers.get("Content-Disposition").split("filename=")[1];
    const link = document.createElement("a");
    link.href = window.URL.createObjectURL(blob);
    link.download = filename;
    link.click();
  } else {
    alert("Operation failed!");
  }
}

document.getElementById("compressForm").addEventListener("submit", async (e) => {
  e.preventDefault();
  await uploadFile(e.target, "/compress");
});

document.getElementById("decompressForm").addEventListener("submit", async (e) => {
  e.preventDefault();
  await uploadFile(e.target, "/decompress");
});
