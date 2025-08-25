from django.shortcuts import render, redirect, get_object_or_404
from django.contrib.auth.hashers import make_password, check_password
from django.http import HttpResponseForbidden
from django.contrib import messages
from .models import Vendor, UserProfile, Product, Order


# ---------------- USER AUTH ----------------
def user_signup(request):
    error = None
    if request.method == 'POST':
        username = request.POST.get('username')
        password = request.POST.get('password')
        email = request.POST.get('email')

        if not username or not password or not email:
            error = "All fields are required."
        elif UserProfile.objects.filter(username=username).exists():
            error = 'Username already exists.'
        elif UserProfile.objects.filter(email=email).exists():
            error = 'Email already exists.'
        else:
            user = UserProfile.objects.create(
                username=username,
                email=email,
                password=make_password(password)
            )
            request.session['user_id'] = user.id
            request.session['user_type'] = 'user'
            return redirect('user_login')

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

    return render(request, 'user_login.html', {'error': error})





# ---------------- VENDOR AUTH ----------------
def vendor_signup(request):
    error = None
    if request.method == 'POST':
        username = request.POST['username']
        password = request.POST['password']
        email = request.POST['email']
        store_name = request.POST.get('store_name', '')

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
            request.session['vendor_id'] = vendor.id
            request.session['user_type'] = 'vendor'
            return redirect('vendor_login')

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
                return redirect('products_vendor')
            else:
                error = "Invalid credentials"
        except Vendor.DoesNotExist:
            error = "Vendor does not exist"

    return render(request, 'vendor_login.html', {'error': error})




# ---------------- LOGOUT ----------------
def logout_view(request):
    request.session.flush()
    return redirect('home')


# ---------------- SHOPPING FLOW ----------------
def product_list(request):
    products = Product.objects.all()
    return render(request, 'products_user.html', {'products': products})


def add_to_cart(request, product_id):
    if request.session.get('user_type') != 'user':
        return HttpResponseForbidden("Only users can add products to cart!")

    product = get_object_or_404(Product, id=product_id)
    user_id = request.session.get('user_id')

    if not user_id:
        return HttpResponseForbidden("You must be logged in to add products to cart!")

    user = get_object_or_404(UserProfile, id=user_id)

    # Create order
    Order.objects.create(user=user, product=product)

    return redirect('order_history')


def checkout(request):
    cart = request.session.get('cart', [])
    user_id = request.session.get('user_id')

    if not user_id:
        return redirect('user_login')

    user = UserProfile.objects.get(id=user_id)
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


def cancel_order(request, order_id):
    user_id = request.session.get('user_id')
    if not user_id:
        return redirect('user_login')

    order = get_object_or_404(Order, id=order_id, user_id=user_id)
    order.delete()
    return redirect('order_history')


# ---------------- HOME ----------------
def home(request):
    return render(request, 'home.html')

def add_product(request):
    # Only vendors should access this
    if request.session.get('user_type') != 'vendor':
        messages.error(request, "Only vendors can add products.")
        return redirect('home')

    if request.method == "POST":
        title = request.POST.get('title')
        description = request.POST.get('description')
        price = request.POST.get('price')
        category = request.POST.get('category')
        image = request.FILES.get('image')

        vendor_id = request.session.get('vendor_id')
        vendor = Vendor.objects.get(id=vendor_id)

        Product.objects.create(
            title=title,
            description=description,
            price=price,
            category=category,
            image=image,
            vendor=vendor   # link product to logged-in vendor
        )

        messages.success(request, "Product added successfully!")
        return redirect('products_vendor')  # go back to add product page

    return render(request, "products_vendor.html")

