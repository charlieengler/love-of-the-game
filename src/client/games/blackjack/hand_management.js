const progressHand = async () => {
    const userID = getCookie("userID");

    if(!userID) {
        window.location.href = "http://localhost:3000/users/auth.html";
    }

    const tableID = document.getElementById("table-id").innerText;

    const data = {
        userID: userID,
        tableID: tableID,
    };

    const res = await submitData("http://localhost:3000/routes/games/blackjack/progress-hand", data);

    if(!res) {
        const errorWindow = document.getElementById("error-window");
        const errorTitle = document.getElementById("error-title");
        const errorMessage = document.getElementById("error-message");

        errorTitle.innerText = "Internal error";
        errorMessage.innerText = "An internal server error has ocurred";

        errorWindow.style.display = "block";

        return;
    }

    if(document.getElementById("progress-hand").className == "start-hand-button") {
        document.getElementById("progress-hand").style.display = "none";
    }
}

const createHitButton = () => {
    const hit = document.createElement("button");

    hit.id = "hit-button";
    hit.className = "hit-button";

    hit.onclick = async function () {
        const userID = getCookie("userID");

        if(!userID) {
            window.location.href = "http://localhost:3000/users/auth.html";
        }

        const tableID = document.getElementById("table-id").innerText;

        const data = {
            userID: userID,
            tableID: tableID,
        };

        const res = await submitData("http://localhost:3000/routes/games/blackjack/hit", data);

        if(!res) {
            const errorWindow = document.getElementById("error-window");
            const errorTitle = document.getElementById("error-title");
            const errorMessage = document.getElementById("error-message");

            errorTitle.innerText = "Internal error";
            errorMessage.innerText = "An internal server error has ocurred";

            errorWindow.style.display = "block";

            return;
        }

        // TODO: Needed logic?
    };

    hit.innerText = "Hit";

    return hit;
}

const createStandButton = () => {
    const stand = document.createElement("button");

    stand.id = "stand-button";
    stand.className = "stand-button";

    stand.onclick = async function () {
        const userID = getCookie("userID");

        if(!userID) {
            window.location.href = "http://localhost:3000/users/auth.html";
        }

        const tableID = document.getElementById("table-id").innerText;

        const data = {
            userID: userID,
            tableID: tableID,
        };

        const res = await submitData("http://localhost:3000/routes/games/blackjack/stand", data);

        if(!res) {
            const errorWindow = document.getElementById("error-window");
            const errorTitle = document.getElementById("error-title");
            const errorMessage = document.getElementById("error-message");

            errorTitle.innerText = "Internal error";
            errorMessage.innerText = "An internal server error has ocurred";

            errorWindow.style.display = "block";

            return;
        }

        // TODO: Needed logic?
    };

    stand.innerText = "Stand";

    return stand;
}

const redealCards = (currentUser, data) => {
    const activeUser = data.activeUser;

    if(!data.users) {
        return;
    }

    const users = data.users;

    if(!data.dealerCards) {
        return;
    }

    const dealerCards = data.dealerCards;

    document.getElementById("dealer-card-table").innerHTML = '';
    document.getElementById("user-card-table").innerHTML = '';

    for (let i = 0; i < users.length; i++) {
        const newHandLabel = document.createElement("div");

        newHandLabel.innerText = users[i].id;

        const newHand = document.createElement("div");

        newHand.appendChild(newHandLabel);

        newHand.id = "player-" + users[i].id + "-cards";

        newHand.className = "hand";

        if(!users[i].hand) {
            continue;
        }

        for (let j = 0; j < users[i].hand.length; j++) {
            generateCardGraphic(users[i].hand[j], newHand);
        }

        newHand.appendChild(document.createElement("br"));

        if(users[i].id == activeUser.id) {
            if(users[i].id == currentUser) {
                newHand.appendChild(createHitButton());
                newHand.appendChild(createStandButton());
            } else {
                const otherUserAction = document.createElement("p");

                otherUserAction.innerText = users[i].id + "'s Turn";

                newHand.appendChild(otherUserAction);
            }
        }

        document.getElementById("user-card-table").appendChild(newHand);
    }

    for (let i = 0; i < dealerCards.length; i++) {
        generateCardGraphic(dealerCards[i], document.getElementById("dealer-card-table"));
    }
}

const statusCheck = () => {
    setInterval(async function () {
        const userID = getCookie("userID");

        if(!userID) {
            window.location.href = "http://localhost:3000/users/auth.html";
        }

        const tableID = getCookie("blackjackTableID");

        if(!tableID) {
            return;
        }

        const data = {
            tableID: tableID,
        };

        const res = await submitData("http://localhost:3000/routes/games/blackjack/check-status", data);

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

        const progressHandButton = document.getElementById("progress-hand");

        if (resData.handEnded) {
            progressHandButton.style.display = "block";
            progressHandButton.innerText = "End Hand";
            progressHandButton.className = "end-hand-button";
        } else {
            progressHandButton.innerText = "Start Hand";
            progressHandButton.className = "start-hand-button";
        }

        if(resData.newHand) {
            const userBet = resData.users.find(x => x.id === userID).bet;

            document.getElementById("setup-window").style.display = "block";

            if(!userBet) {
                document.getElementById("bet-value-setup").innerText = '';
                document.getElementById("bet-value-input").style.display = "block";
                document.getElementById("place-bet-button").style.display = "block";
            }
        } else {
            document.getElementById("setup-window").style.display = "none";
            document.getElementById("stats-board").style.display = "block";
        }

        const userBet = resData.users.find(x => x.id === userID).bet;
        const userBalance = resData.users.find(x => x.id === userID).balance;

        if(userBet) {
            document.getElementById("bet-value").innerText = "$" + userBet;
        } else {
            document.getElementById("bet-value").innerText = "$0";
        }

        document.getElementById("balance-value").innerText = "$" + userBalance;

        if(!resData.activeUser) {
            return;
        }

        redealCards(userID, resData);
    }, 1000);
}
