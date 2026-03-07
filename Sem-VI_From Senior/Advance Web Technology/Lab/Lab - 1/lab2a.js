const express = require('express');
const path = require('path');

const app = express();
const PORT = 3000;

// Serve static files from "public" folder
app.use(express.static(path.join(__dirname, 'public')));

app.get('/', (req, res) => {
    res.sendFile(path.join(__dirname, 'public', 'lab1.html'));  // ✅ Fix: Include 'public'
});

app.listen(PORT, () => {
    console.log(`Server is running at http://localhost:${PORT}`); // ✅ Fix: Use backticks
});
