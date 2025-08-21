from django.shortcuts import render, redirect, get_object_or_404
from django.contrib.auth.hashers import make_password, check_password
from .models import Vendor, UserProfile, Product, Order


# ---------------- USER AUTH ----------------

def user_signup(request):
    error = None
    if request.method == 'POST':
        username = request.POST['username']
        password = request.POST['password']
        email = request.POST['email']

        try:
            if UserProfile.objects.filter(username=username).exists():
                error = 'Username already exists.'
            elif UserProfile.objects.filter(email=email).exists():
                error = 'Email already exists.'
            else:
                user = UserProfile.objects.create(
                    username=username,
                    email=email,
                    password=make_password(password)
                )
                return redirect('user_login')
        except Exception as e:
            error = str(e)

    return render(request, 'user_signup.html', {'error': error})


def user_login(request):
    error = None
    if request.method == 'POST':
        username = request.POST['username']
        password = request.POST['password']

        try:
            user = UserProfile.objects.get(username=username)
            if check_password(password, user.password):
                request.session['user_id'] = user.id
                request.session['user_type'] = 'user'
                return redirect('product_list')
            else:
                error = "Invalid credentials"
        except UserProfile.DoesNotExist:
            error = "User does not exist"

    return render(request, 'user_login.html', {'error': error})


# ---------------- VENDOR AUTH ----------------

def vendor_signup(request):
    error = None
    if request.method == 'POST':
        username = request.POST['username']
        password = request.POST['password']
        email = request.POST['email']
        store_name = request.POST.get('store_name', '')

        try:
            if Vendor.objects.filter(username=username).exists():
                error = 'Username already exists.'
            elif Vendor.objects.filter(email=email).exists():
                error = 'Email already exists.'
            else:
                vendor = Vendor.objects.create(
                    username=username,
                    store_name=store_name,
                    email=email,
                    password=make_password(password)
                )
                return redirect('vendor_login')
        except Exception as e:
            error = str(e)

    return render(request, 'vendor_signup.html', {'error': error})


def vendor_login(request):
    error = None
    if request.method == 'POST':
        username = request.POST['username']
        password = request.POST['password']

        try:
            vendor = Vendor.objects.get(username=username)
            if check_password(password, vendor.password):
                request.session['vendor_id'] = vendor.id
                request.session['user_type'] = 'vendor'
                return redirect('vendor_dashboard')
            else:
                error = "Invalid credentials"
        except Vendor.DoesNotExist:
            error = "Vendor does not exist"

    return render(request, 'vendor_login.html', {'error': error})


# ---------------- LOGOUT ----------------

def logout_view(request):
    request.session.flush()  # clears session
    return redirect('home')


# ---------------- SHOPPING FLOW ----------------

def product_list(request):
    products = Product.objects.all()
    return render(request, 'products.html', {'products': products})


def add_to_cart(request, product_id):
    product = get_object_or_404(Product, id=product_id)
    request.session.setdefault('cart', []).append(product_id)
    request.session.modified = True
    return redirect('product_list')


def checkout(request):
    cart = request.session.get('cart', [])
    user_id = request.session.get('user_id')

    if not user_id:
        return redirect('user_login')

    try:
        user = UserProfile.objects.get(id=user_id)
    except UserProfile.DoesNotExist:
        return redirect('user_login')

    products = Product.objects.filter(id__in=cart)
    for product in products:
        Order.objects.create(user=user, product=product)

    request.session['cart'] = []
    return redirect('order_history')


def order_history(request):
    user_id = request.session.get('user_id')
    if not user_id:
        return redirect('user_login')

    user = UserProfile.objects.get(id=user_id)
    orders = Order.objects.filter(user=user)
    return render(request, 'orders.html', {'orders': orders})
# Add vendor dashboard view
def vendor_dashboard(request):
    vendor_id = request.session.get('vendor_id')
    if not vendor_id:
        return redirect('vendor_login')
    vendor = Vendor.objects.get(id=vendor_id)
    # You can add vendor-specific data here
    return render(request, 'vendor_dashboard.html', {'vendor': vendor})


def home(request):
    return render(request, 'home.html')


def cancel_order(request, order_id):
    # Implement your cancel order logic here
    pass
