const placeBet = async () => {
    const userID = getCookie("userID");

    if(!userID) {
        window.location.href = "http://localhost:3000/users/auth.html";
    }

    const tableID = document.getElementById("table-id").innerText;
    const bet = document.getElementById("bet-value-input").value;

    const data = {
        userID: userID,
        tableID: tableID,
        bet: Number(bet),
    };

    const res = await submitData("http://localhost:3000/routes/games/blackjack/bet", data);

    if(!res) {
        const errorWindow = document.getElementById("error-window");
        const errorTitle = document.getElementById("error-title");
        const errorMessage = document.getElementById("error-message");

        errorTitle.innerText = "Internal error";
        errorMessage.innerText = "An internal server error has ocurred";

        errorWindow.style.display = "block";

        return;
    }

    const resData = res[0];

    document.getElementById("table-id").innerText = resData.tableID;
    document.getElementById("user-id").innerText = resData.userID;
    document.getElementById("bet-value").innerText = resData.bet;

    document.getElementById("bet-value-input").style.display = "none";
    document.getElementById("place-bet-button").style.display = "none";
    document.getElementById("bet-value-setup").innerText = resData.bet;
}
