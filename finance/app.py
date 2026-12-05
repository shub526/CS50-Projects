import os
from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    """Show portfolio of stocks"""
    user = db.execute("SELECT cash FROM users WHERE id = ?",
                      session["user_id"])[0]
    cash = user["cash"]

    # Get user's stock portfolio
    stocks = db.execute("""
        SELECT symbol, SUM(shares) as total_shares
        FROM transactions
        WHERE user_id = ?
        GROUP BY symbol
        HAVING total_shares > 0
    """, session["user_id"])

    # Initialize variables for portfolio value
    portfolio_value = 0
    stocks_data = []

    # Get current price for each stock and calculate totals
    for stock in stocks:
        quote = lookup(stock["symbol"])
        stock_value = quote["price"] * stock["total_shares"]
        stocks_data.append({
            "symbol": stock["symbol"],
            "name": quote["name"],
            "shares": stock["total_shares"],
            "price": quote["price"],
            "total": stock_value
        })
        portfolio_value += stock_value

    # Calculate grand total (stocks + cash)
    grand_total = cash + portfolio_value

    return render_template("index.html",
                           stocks=stocks_data,
                           cash=cash,
                           grand_total=grand_total)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol").upper()
        shares = request.form.get("shares")

        # Validate symbol
        if not symbol:
            return apology("must provide symbol")

        # Validate shares
        try:
            shares = int(shares)
            if shares <= 0:
                return apology("must provide positive number of shares")
        except ValueError:
            return apology("must provide valid number of shares")

        # Lookup stock price
        stock = lookup(symbol)
        if not stock:
            return apology("invalid symbol")

        # Calculate total cost
        total_cost = stock["price"] * shares

        # Check user's balance
        user_cash = db.execute(
            "SELECT cash FROM users WHERE id = ?", session["user_id"])[0]["cash"]

        if user_cash < total_cost:
            return apology("can't afford")

        # Update user's cash
        db.execute("UPDATE users SET cash = cash - ? WHERE id = ?",
                   total_cost, session["user_id"])

        # Record transaction
        db.execute("""
            INSERT INTO transactions (user_id, symbol, shares, price, type)
            VALUES (?, ?, ?, ?, 'buy')
        """, session["user_id"], symbol, shares, stock["price"])

        flash("Bought!")
        return redirect("/")

    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    transactions = db.execute("""
        SELECT symbol, shares, price, transacted, type
        FROM transactions
        WHERE user_id = ?
        ORDER BY transacted DESC
    """, session["user_id"])

    return render_template("history.html", transactions=transactions)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username")

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password")

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get(
                "username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password")

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    if request.method == "POST":
        # Ensure symbol was submitted
        symbol = request.form.get("symbol")
        if not symbol:
            return apology("must provide symbol")

        # Look up the stock symbol
        quoted = lookup(symbol.upper())

        # Check if symbol is valid
        if not quoted:
            return apology("invalid symbol")

        # Render quoted template with stock info
        return render_template("quoted.html",
                               name=quoted["name"],
                               symbol=quoted["symbol"],
                               price=quoted["price"])

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    # Forget any user_id
    session.clear()

    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username")

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password")

        # Ensure confirmation was submitted and matches password
        elif not request.form.get("confirmation") or request.form.get("password") != request.form.get("confirmation"):
            return apology("passwords must match")

        # Hash the password
        hash = generate_password_hash(request.form.get("password"))

        # Insert the new user into the database
        try:
            rows = db.execute("INSERT INTO users (username, hash) VALUES (?, ?)",
                              request.form.get("username"), hash)
        except:
            return apology("username already exists")

        # Remember which user has logged in
        session["user_id"] = rows

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol").upper()
        shares = request.form.get("shares")

        # Validate inputs
        if not symbol:
            return apology("must select stock")

        try:
            shares = int(shares)
            if shares <= 0:
                return apology("must provide positive number of shares")
        except ValueError:
            return apology("must provide valid number of shares")

        # Check user's current holdings
        stock = db.execute("""
            SELECT symbol, SUM(shares) as total_shares
            FROM transactions
            WHERE user_id = ? AND symbol = ?
            GROUP BY symbol
            HAVING total_shares > 0
        """, session["user_id"], symbol)

        if not stock or stock[0]["total_shares"] < shares:
            return apology("not enough shares")

        # Get current stock price
        quoted = lookup(symbol)
        if not quoted:
            return apology("invalid symbol")

        # Calculate sale value
        sale_value = quoted["price"] * shares

        # Update database
        try:
            # Update user cash
            db.execute("UPDATE users SET cash = cash + ? WHERE id = ?",
                       sale_value, session["user_id"])

            # Record transaction
            db.execute("""
                INSERT INTO transactions (user_id, symbol, shares, price, type)
                VALUES (?, ?, ?, ?, 'sell')
            """, session["user_id"], symbol, -shares, quoted["price"])

            flash("Sold!")
            return redirect("/")

        except Exception as e:
            return apology(f"transaction failed: {str(e)}")

    else:
        # GET request - show sell form
        stocks = db.execute("""
            SELECT symbol
            FROM transactions
            WHERE user_id = ?
            GROUP BY symbol
            HAVING SUM(shares) > 0
        """, session["user_id"])

        return render_template("sell.html", stocks=stocks)
