const STORAGE_KEY = "students-web-analyzer";

let students = loadStudents();

const studentForm = document.getElementById("studentForm");
const formMsg = document.getElementById("formMsg");
const studentsTableBody = document.getElementById("studentsTableBody");
const searchBtn = document.getElementById("searchBtn");
const searchRegNo = document.getElementById("searchRegNo");
const searchResult = document.getElementById("searchResult");
const topperBox = document.getElementById("topperBox");
const statsBox = document.getElementById("statsBox");
const gradeBox = document.getElementById("gradeBox");
const clearAllBtn = document.getElementById("clearAllBtn");

studentForm.addEventListener("submit", onAddStudent);
searchBtn.addEventListener("click", onSearchStudent);
clearAllBtn.addEventListener("click", onClearAll);

renderAll();

function loadStudents() {
  try {
    const raw = localStorage.getItem(STORAGE_KEY);
    return raw ? JSON.parse(raw) : [];
  } catch (err) {
    return [];
  }
}

function persist() {
  localStorage.setItem(STORAGE_KEY, JSON.stringify(students));
}

function calc(marks) {
  const total = marks.reduce((sum, m) => sum + m, 0);
  const average = total / 3;
  let grade = "F";
  if (average >= 75) {
    grade = "A";
  } else if (average >= 60) {
    grade = "B";
  } else if (average >= 40) {
    grade = "C";
  }
  return { total, average, grade };
}

function isValidMark(mark) {
  return Number.isFinite(mark) && mark >= 0 && mark <= 100;
}

function showMsg(text, type) {
  formMsg.className = `msg ${type}`;
  formMsg.textContent = text;
}

function onAddStudent(e) {
  e.preventDefault();

  const regNo = Number(document.getElementById("regNo").value.trim());
  const name = document.getElementById("name").value.trim();
  const marks = [
    Number(document.getElementById("m1").value),
    Number(document.getElementById("m2").value),
    Number(document.getElementById("m3").value),
  ];

  if (!Number.isInteger(regNo) || regNo <= 0) {
    showMsg("Invalid Reg No.", "error");
    return;
  }

  if (!name) {
    showMsg("Name is required.", "error");
    return;
  }

  if (students.some((s) => s.regNo === regNo)) {
    showMsg("Duplicate Reg No not allowed.", "error");
    return;
  }

  if (!marks.every(isValidMark)) {
    showMsg("Marks must be between 0 and 100.", "error");
    return;
  }

  const { total, average, grade } = calc(marks);
  students.push({ regNo, name, marks, total, average, grade });

  persist();
  studentForm.reset();
  showMsg("Student added successfully.", "ok");
  renderAll();
}

function onSearchStudent() {
  const regNo = Number(searchRegNo.value.trim());
  if (!Number.isInteger(regNo) || regNo <= 0) {
    searchResult.innerHTML = "<p class='error'>Enter a valid Reg No.</p>";
    return;
  }

  const student = students.find((s) => s.regNo === regNo);
  if (!student) {
    searchResult.innerHTML = "<p class='error'>Student not found.</p>";
    return;
  }

  searchResult.innerHTML = `
    <div class="card" style="margin-top:12px;">
      <p><strong>${student.name}</strong> (Reg No: ${student.regNo})</p>
      <p>Marks: ${student.marks.map((m) => m.toFixed(2)).join(", ")}</p>
      <p>Total: ${student.total.toFixed(2)} | Average: ${student.average.toFixed(2)} | Grade: ${student.grade === "F" ? "Fail" : student.grade}</p>
      <div class="grid">
        <label>New Mark 1 <input id="u1" type="number" min="0" max="100" step="0.01" value="${student.marks[0]}" /></label>
        <label>New Mark 2 <input id="u2" type="number" min="0" max="100" step="0.01" value="${student.marks[1]}" /></label>
        <label>New Mark 3 <input id="u3" type="number" min="0" max="100" step="0.01" value="${student.marks[2]}" /></label>
      </div>
      <div class="actions">
        <button id="updateBtn">Update Marks</button>
      </div>
      <p id="updateMsg" class="msg"></p>
    </div>
  `;

  const updateBtn = document.getElementById("updateBtn");
  updateBtn.addEventListener("click", () => {
    const newMarks = [
      Number(document.getElementById("u1").value),
      Number(document.getElementById("u2").value),
      Number(document.getElementById("u3").value),
    ];

    if (!newMarks.every(isValidMark)) {
      const updateMsg = document.getElementById("updateMsg");
      updateMsg.className = "msg error";
      updateMsg.textContent = "Marks must be between 0 and 100.";
      return;
    }

    const idx = students.findIndex((s) => s.regNo === regNo);
    const { total, average, grade } = calc(newMarks);
    students[idx] = {
      ...students[idx],
      marks: newMarks,
      total,
      average,
      grade,
    };

    persist();
    renderAll();
    onSearchStudent();

    const updateMsg = document.getElementById("updateMsg");
    updateMsg.className = "msg ok";
    updateMsg.textContent = "Marks updated.";
  });
}

function onClearAll() {
  const yes = confirm("Clear all saved student data?");
  if (!yes) {
    return;
  }
  students = [];
  persist();
  renderAll();
  showMsg("All data cleared.", "ok");
  searchResult.innerHTML = "";
}

function renderAll() {
  renderTable();
  renderTopper();
  renderStats();
  renderGradeDistribution();
}

function renderTable() {
  if (students.length === 0) {
    studentsTableBody.innerHTML = "<tr><td colspan='8'>No student records.</td></tr>";
    return;
  }

  const rows = students
    .slice()
    .sort((a, b) => a.regNo - b.regNo)
    .map(
      (s) => `
      <tr>
        <td>${s.regNo}</td>
        <td>${escapeHtml(s.name)}</td>
        <td>${s.marks[0].toFixed(2)}</td>
        <td>${s.marks[1].toFixed(2)}</td>
        <td>${s.marks[2].toFixed(2)}</td>
        <td>${s.total.toFixed(2)}</td>
        <td>${s.average.toFixed(2)}</td>
        <td>${s.grade === "F" ? "Fail" : s.grade}</td>
      </tr>
    `
    )
    .join("");

  studentsTableBody.innerHTML = rows;
}

function renderTopper() {
  if (students.length === 0) {
    topperBox.innerHTML = "<p>No data.</p>";
    return;
  }

  const highest = Math.max(...students.map((s) => s.total));
  const toppers = students.filter((s) => s.total === highest);

  topperBox.innerHTML = `
    <p><strong>Highest Total:</strong> ${highest.toFixed(2)}</p>
    ${toppers
      .map((s) => `<p>${escapeHtml(s.name)} (Reg ${s.regNo})</p>`)
      .join("")}
  `;
}

function renderStats() {
  if (students.length === 0) {
    statsBox.innerHTML = "<p>No data.</p>";
    return;
  }

  const totals = students.map((s) => s.total);
  const classAverage = totals.reduce((sum, t) => sum + t, 0) / totals.length;
  const highest = Math.max(...totals);
  const lowest = Math.min(...totals);

  statsBox.innerHTML = `
    <p><strong>Class Average:</strong> ${classAverage.toFixed(2)}</p>
    <p><strong>Highest Total:</strong> ${highest.toFixed(2)}</p>
    <p><strong>Lowest Total:</strong> ${lowest.toFixed(2)}</p>
  `;
}

function renderGradeDistribution() {
  if (students.length === 0) {
    gradeBox.innerHTML = "<p>No data.</p>";
    return;
  }

  const dist = { A: 0, B: 0, C: 0, F: 0 };
  students.forEach((s) => {
    dist[s.grade] += 1;
  });

  gradeBox.innerHTML = `
    <p>A: ${dist.A}</p>
    <p>B: ${dist.B}</p>
    <p>C: ${dist.C}</p>
    <p>Fail: ${dist.F}</p>
  `;
}

function escapeHtml(text) {
  return text
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/\"/g, "&quot;")
    .replace(/'/g, "&#039;");
}
