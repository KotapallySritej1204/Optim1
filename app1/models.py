from django.db import models


class Vendor(models.Model):
    username = models.CharField(max_length=150, unique=True,null=True, blank=True)
    store_name = models.CharField(max_length=255)
    email = models.EmailField(unique=True,null=True, blank=True)
    password = models.CharField(max_length=128,null=True, blank=True)  # hashed password

    def __str__(self):
        return self.store_name


class UserProfile(models.Model):
    username = models.CharField(max_length=150, unique=True,null=True, blank=True)
    email = models.EmailField(unique=True,null=True, blank=True)
    password = models.CharField(max_length=128,null=True, blank=True)  # hashed password

    def __str__(self):
        return self.username


class Product(models.Model):
    vendor = models.ForeignKey(Vendor, on_delete=models.CASCADE,null=True, blank=True)
    title = models.CharField(max_length=255)
    description = models.TextField()
    price = models.DecimalField(max_digits=10, decimal_places=2)
    category = models.CharField(max_length=100)
    image = models.ImageField(upload_to='products/', blank=True, null=True)
    def __str__(self):
        return self.title


class Order(models.Model):
    user = models.ForeignKey(UserProfile, on_delete=models.CASCADE)   # FIXED
    product = models.ForeignKey(Product, on_delete=models.CASCADE)
    timestamp = models.DateTimeField(auto_now_add=True)

    def __str__(self):
        return f"Order {self.id} by {self.user.username}"
