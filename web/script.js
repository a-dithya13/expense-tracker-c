fetch("expenses.csv")
    .then(response => response.text())
    .then(data => processCSV(data));

function processCSV(csv) {
    const lines = csv.trim().split("\n");
    const rows = lines.slice(1); // skip header

    const tableBody = document.querySelector("#expenseTable tbody");
    const categoryTotals = {};

    rows.forEach(line => {
        const [id, category, amount, day, month, year] = line.split(",");

        // Table row
        const tr = document.createElement("tr");
        tr.innerHTML = `
            <td>${id}</td>
            <td>${category}</td>
            <td>${parseFloat(amount).toFixed(2)}</td>
            <td>${day}-${month}-${year}</td>
        `;
        tableBody.appendChild(tr);

        // Category summary
        categoryTotals[category] =
            (categoryTotals[category] || 0) + parseFloat(amount);
    });

    // Render category summary
    const summaryList = document.getElementById("categorySummary");
    for (const cat in categoryTotals) {
        const li = document.createElement("li");
        li.textContent = `${cat}: ${categoryTotals[cat].toFixed(2)}`;
        summaryList.appendChild(li);
    }
}
