const joinTable = async () => {
    const userID = getCookie("userID");

    if(!userID) {
        window.location.href = "http://localhost:3000/users/auth.html";
    }

    const tableID = document.getElementById("table-id-input").value;

    const data = {
        userID: userID,
        tableID: tableID,
    };

    const res = await submitData("http://localhost:3000/routes/games/blackjack/join-table", data);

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

    setCookie("blackjackTableID", resData.tableID, 365);

    document.getElementById("table-id").innerText = resData.tableID;
    document.getElementById("user-id").innerText = resData.userID;

    document.getElementById("table-id-input").style.display = "none";
    document.getElementById("table-id-setup").innerText = resData.tableID;
    document.getElementById("join-table-button").style.display = "none";

    statusCheck();
}
