
"use strict";

const WIN_LINES = [
  [0,1,2], [3,4,5], [6,7,8],
  [0,3,6], [1,4,7], [2,5,8],
  [0,4,8], [2,4,6]
];

let board = Array(9).fill(" ");
let turn = "X";
let vsAI = true;
let gameOver = false;

let scores = {
  X: 0,
  O: 0,
  draw: 0
};

const cells = [...document.querySelectorAll(".cell")];
const statusText = document.getElementById("statusText");

const scoreX = document.getElementById("scoreX");
const scoreO = document.getElementById("scoreO");
const scoreDraw = document.getElementById("scoreDraw");

const aiMode = document.getElementById("aiMode");
const humanMode = document.getElementById("humanMode");
const oLabel = document.getElementById("oLabel");

function findWinner(b) {
  for (const line of WIN_LINES) {
    const [a, c, d] = line;

    if (
      b[a] !== " " &&
      b[a] === b[c] &&
      b[c] === b[d]
    ) {
      return {
        winner: b[a],
        line
      };
    }
  }

  return null;
}

function isFull(b) {
  return !b.includes(" ");
}

function minimax(b, aiTurn, depth) {
  const result = findWinner(b);

  if (result?.winner === "O") return 10 - depth;
  if (result?.winner === "X") return depth - 10;
  if (isFull(b)) return 0;

  let best = aiTurn
    ? -Infinity
    : Infinity;

  for (let i = 0; i < 9; i++) {
    if (b[i] !== " ") continue;

    b[i] = aiTurn ? "O" : "X";

    const score = minimax(
      b,
      !aiTurn,
      depth + 1
    );

    b[i] = " ";

    best = aiTurn
      ? Math.max(best, score)
      : Math.min(best, score);
  }

  return best;
}

function bestMove(b) {
  let bestScore = -Infinity;
  let move = -1;

  for (let i = 0; i < 9; i++) {
    if (b[i] !== " ") continue;

    b[i] = "O";

    const score = minimax(b, false, 0);

    b[i] = " ";

    if (score > bestScore) {
      bestScore = score;
      move = i;
    }
  }

  return move;
}

function updateBoard() {
  cells.forEach((cell, i) => {
    const value = board[i];

    cell.textContent = value === " " ? "" : value;

    cell.className = "cell";

    if (value === "X") cell.classList.add("x");
    if (value === "O") cell.classList.add("o");

    cell.disabled =
      value !== " " ||
      gameOver ||
      (vsAI && turn === "O");
  });
}

function updateScores() {
  scoreX.textContent = scores.X;
  scoreO.textContent = scores.O;
  scoreDraw.textContent = scores.draw;
}

function setStatus(message) {
  statusText.textContent = message;
}

function finishGame(result) {
  gameOver = true;

  if (result) {
    scores[result.winner]++;

    result.line.forEach(index => {
      cells[index].classList.add("win");
    });

    if (vsAI) {
      setStatus(
        result.winner === "X"
          ? "🎉 Tabriklaymiz! Siz g'olib bo'ldingiz!"
          : "🤖 AI g'olib bo'ldi!"
      );
    } else {
      setStatus(
        `🏆 ${result.winner} o'yinchi g'olib bo'ldi!`
      );
    }

  } else {
    scores.draw++;
    setStatus("🤝 Durang! Yaxshi o'yin!");
  }

  updateScores();
  updateBoard();
}

function makeMove(index) {
  if (
    gameOver ||
    board[index] !== " " ||
    (vsAI && turn === "O")
  ) return;

  board[index] = turn;

  const result = findWinner(board);

  if (result) {
    updateBoard();
    finishGame(result);
    return;
  }

  if (isFull(board)) {
    updateBoard();
    finishGame(null);
    return;
  }

  turn = turn === "X" ? "O" : "X";

  updateBoard();

  if (vsAI && turn === "O") {
    setStatus("🤖 AI o'ylamoqda...");

    // AI yurishi
    window.setTimeout(() => {
      if (gameOver || turn !== "O") return;

      const move = bestMove(board);

      if (move !== -1) {
        board[move] = "O";

        const aiResult = findWinner(board);

        if (aiResult) {
          updateBoard();
          finishGame(aiResult);
          return;
        }

        if (isFull(board)) {
          updateBoard();
          finishGame(null);
          return;
        }
      }

      turn = "X";
      updateBoard();
      setStatus("Sizning navbatingiz — X");
    }, 450);

  } else {
    setStatus(
      `Navbat: ${turn} o'yinchi`
    );
  }
}

function newGame() {
  board = Array(9).fill(" ");
  turn = "X";
  gameOver = false;

  updateBoard();
  setStatus("Sizning navbatingiz — X");
}

function changeMode(ai) {
  vsAI = ai;

  aiMode.classList.toggle("active", ai);
  humanMode.classList.toggle("active", !ai);

  oLabel.textContent = ai
    ? "AI PLAYER"
    : "PLAYER O";

  newGame();
}

cells.forEach(cell => {
  cell.addEventListener("click", () => {
    const index = Number(cell.dataset.index);
    makeMove(index);
  });
});

aiMode.addEventListener("click", () => {
  changeMode(true);
});

humanMode.addEventListener("click", () => {
  changeMode(false);
});

document.getElementById("restart")
  .addEventListener("click", newGame);

document.getElementById("resetScore")
  .addEventListener("click", () => {
    scores = {
      X: 0,
      O: 0,
      draw: 0
    };

    updateScores();
    newGame();
  });

updateBoard();
updateScores();
